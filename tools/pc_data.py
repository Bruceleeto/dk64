#!/usr/bin/env python3
"""Turn splat's MIPS data asm (asm/data/**/*.s) into x86 gas for the PC build.

Layout and labels are kept exactly; each value is emitted at its directive's
width in native (little-endian) order, so u32/u16/float reads see the right
value. Where the C declares a label as an array of bytes or halfwords
(c_widths()), its .words are split big-endian into those first. Where it
declares a struct (c_structs()), the label is re-emitted field by field.
Jump tables into asm labels (.L*) are dead in the all-C build and become 0.

Also writes pins.ld, a linker script of PROVIDE()s: the symbol pins
(undefined_syms*.txt, the relative ones in undefined_syms_rel.txt winning) and
the __imp_ aliases of imported functions (tools/import_fn.py cmd_obj). They
can't be .set in an object: ELF can't define a symbol relative to one that is
undefined in the same file.

Output goes under build/ only (it is derived from the ROM).
"""
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DIRECTIVES = {".word": ".long", ".short": ".short", ".half": ".short", ".byte": ".byte",
              ".float": ".float", ".double": ".double", ".space": ".space", ".asciz": ".asciz",
              ".ascii": ".ascii"}


WIDTH_TYPES = {1: r"u8|s8|char|unsigned char|signed char|uchar", 2: r"u16|s16|short|unsigned short|ush"}


SYM_FILES = ["undefined_syms.txt", "undefined_syms_auto.us.txt", "undefined_funcs_auto.us.txt",
             "undefined_syms_ptr.txt", "undefined_syms_rel.txt"]


def sym_pins():
    """name -> right-hand side of every pin in the undefined_syms files."""
    vals = {}
    for name in SYM_FILES:
        text = re.sub(r"/\*.*?\*/", "", open(os.path.join(ROOT, name)).read(), flags=re.S)
        for m in re.finditer(r"^\s*(\w+)\s*=\s*([^;]+);", text, re.M):
            vals[m.group(1)] = m.group(2).strip()
    return vals


NUMERIC_PINS = {}
PIN_NUMBERS = {}  # every name pinned to a plain number: name -> value


def c_word_widths():
    """Names declared with a 4- or 8-byte scalar type or as a pointer (what
    c_widths and c_structs leave out): their layout matters for aliases."""
    out = {}
    base4 = r"u32|s32|f32|int|long|float|uint|unsigned int|unsigned long|UNK_TYPE4"
    base8 = r"u64|s64|f64|double|OSTime|long long|unsigned long long"
    for _, text, rename in c_sources():
        for w, types in ((4, base4), (8, base8)):
            pat = r"^\s*(?:extern\s+)?(?:static\s+)?(?:const\s+)?(?:volatile\s+)?(?:%s)\s+(\w+)\s*(?:\[[^\]]*\]\s*)*;" % types
            for m in re.finditer(pat, text, re.M):
                out.setdefault(rename.get(m.group(1), m.group(1)), w)
        for m in re.finditer(r"^\s*(?:extern\s+)?(?:static\s+)?(?:const\s+)?[\w ]+\*+\s*(?:const\s+)?(\w+)\s*(?:\[[^\]]*\]\s*)*;", text, re.M):
            out.setdefault(rename.get(m.group(1), m.group(1)), 4)
    return out


def c_sources():
    """(is_header, text, rename) for the C the game is built from. Imported
    functions use another repo's names; rename maps them to ours (.syms)."""
    for base in ("include", "src", "imported"):
        for dirpath, _, files in os.walk(os.path.join(ROOT, base)):
            for fn in sorted(files):
                if not fn.endswith((".h", ".c")):
                    continue
                path = os.path.join(dirpath, fn)
                rename = {}
                syms = path[:-2] + ".syms"
                if base == "imported" and os.path.exists(syms):
                    for line in open(syms):
                        f = line.split()
                        if len(f) >= 2 and not f[0].startswith("#"):
                            rename[f[0]] = f[1]
                yield fn.endswith(".h"), open(path, errors="replace").read(), rename


def c_widths():
    """Labels whose C declaration is a byte or halfword array/scalar, and
    pointer tables (`u16 *X[]`) whose targets are."""
    widths = {}
    pointees = {}
    for _, text, rename in c_sources():
        for w, types in WIDTH_TYPES.items():
            pat = r"^\s*(?:extern\s+)?(?:const\s+)?(?:volatile\s+)?(?:%s)\s+(\w+)\s*(?:\[[^\]]*\]\s*)*;" % types
            for m in re.finditer(pat, text, re.M):
                widths.setdefault(rename.get(m.group(1), m.group(1)), w)
            pat = r"^\s*(?:extern\s+)?(?:const\s+)?(?:%s)\s*\*\s*(\w+)\s*\[[^\]]*\]\s*;" % types
            for m in re.finditer(pat, text, re.M):
                pointees.setdefault(rename.get(m.group(1), m.group(1)), w)
    return widths, pointees


def pointee_widths(srcs, widths, pointees, structs=None, tables=None):
    """Give the labels a typed pointer table lists the table's element type."""
    for src in srcs:
        label = None
        for line in open(src):
            m = re.match(r"\s*[dg]label\s+(\S+)", line)
            if m:
                label = m.group(1)
                continue
            if label in pointees or (tables and label in tables):
                m = re.search(r"\.word\s+(\w+)", line)
                if m and not m.group(1).startswith("0x"):
                    if label in pointees:
                        widths.setdefault(m.group(1), pointees[label])
                    else:
                        structs.setdefault(m.group(1), tables[label])


BASE_SIZES = {}
for _t in ("u8", "s8", "char", "uchar", "UNK_TYPE1", "bool8"):
    BASE_SIZES[_t] = 1
for _t in ("u16", "s16", "short", "ush", "UNK_TYPE2"):
    BASE_SIZES[_t] = 2
for _t in ("u32", "s32", "int", "long", "f32", "float", "UNK_TYPE4", "UNK_PTR", "OSMesg", "uint", "Gfx*"):
    BASE_SIZES[_t] = 4
for _t in ("u64", "s64", "f64", "double"):
    BASE_SIZES[_t] = 8

FIELD_RE = re.compile(r"^(?:(?:const|volatile|unsigned|signed|struct)\s+)*(\w+)\s*(\*+)?\s*\(?\s*(\*+)?\s*(\w+)\s*\)?\s*((?:\[[^\]]*\])*)\s*(\([^)]*\))?$")


def _dims(text):
    n = 1
    for d in re.findall(r"\[([^\]]*)\]", text):
        if not re.fullmatch(r"[\s0-9A-Fa-fx+\-*/()]+", d):
            return None
        n *= int(eval(d))
    return n


def _members(body):
    """Split a struct body into its members at brace depth 0: plain field
    strings, or (kind, inner body, trailing declarator) for nested blocks."""
    out, cur, i = [], "", 0
    while i < len(body):
        c = body[i]
        if c == "{":
            depth, j = 1, i + 1
            while depth:
                depth += {"{": 1, "}": -1}.get(body[j], 0)
                j += 1
            k = body.index(";", j)
            kind = cur.split()[0] if cur.split() else ""
            out.append((kind, body[i + 1:j - 1], " ".join(body[j:k].split())))
            cur, i = "", k + 1
            continue
        if c == ";":
            if cur.strip():
                out.append(" ".join(cur.split()))
            cur = ""
        else:
            cur += c
        i += 1
    if cur.strip():
        out.append(" ".join(cur.split()))
    return out


def _layout(body, structs, union=False, ptrs=None):
    """[(offset, width)] and (size, align) of a struct body, or None. A
    union lays out as its first member that has a layout. ptrs, if given,
    collects (offset, struct type) of each `T *field` whose T is a struct."""
    fields = []
    off = 0
    align = 1
    for f in _members(body):
        if isinstance(f, tuple):
            kind, inner, decl = f
            if kind not in ("struct", "union"):
                return None
            lay = _layout(inner, structs, kind == "union")
            if not lay:
                return None
            sub, size, al = lay
            n = 1
            if decl:
                dm = re.fullmatch(r"\w+\s*((?:\[[^\]]*\]\s*)*)", decl)
                n = _dims(dm.group(1)) if dm else None
                if n is None:
                    return None
        else:
            if ":" in f:
                return None
            m = FIELD_RE.match(f)
            if not m:
                return None
            typ, ptr, fptr, _, dims, fargs = m.groups()
            n = _dims(dims)
            if n is None:
                return None
            if ptr or fptr or fargs:
                sub, size, al = [(0, 4)], 4, 4
                if ptrs is not None and ptr == "*" and not fptr and not fargs and typ in structs \
                        and typ not in BASE_SIZES and len(structs[typ][0]) > 1:
                    ptrs.append(("here", typ, n))
            elif typ in BASE_SIZES:
                w = BASE_SIZES[typ]
                sub, size, al = [(0, w)], w, w
            elif typ in structs:
                sub, size, al = structs[typ]
                if ptrs is not None and ("ptr", typ) in structs:
                    ptrs.append(("sub", structs[("ptr", typ)], n, size))
            else:
                return None
        if union:
            # every member must parse (for the size); the first one's fields win
            if not fields:
                fields = [(o, w) for i in range(n) for o, w in [(i * size + o2, w2) for o2, w2 in sub]]
            off = max(off, n * size)
            align = max(align, al)
            continue
        off = (off + al - 1) // al * al
        if ptrs is not None and ptrs and isinstance(ptrs[-1][0], str):
            e = ptrs.pop()
            if e[0] == "here":
                ptrs += [(off + i * 4, e[1]) for i in range(e[2])]
            else:
                ptrs += [(off + i * e[3] + o, t) for i in range(e[2]) for o, t in e[1]]
        for i in range(n):
            fields += [(off + i * size + o, w) for o, w in sub]
        off += n * size
        align = max(align, al)
    if not fields:
        return None
    return fields, (off + align - 1) // align * align, align


STRUCT_RE = re.compile(r"(typedef\s+)?\b(struct|union)\s*(\w*)\s*\{")
ENUM_RE = re.compile(r"typedef\s+enum\s*\w*\s*\{[^}]*\}\s*(\w+)\s*;")
SCALAR_RE = re.compile(r"^\s*typedef\s+(\w+)\s+(\w+)\s*;", re.M)
TAG_RE = re.compile(r"typedef\s+(?:struct|union)\s+(\w+)\s+(\w+)\s*;")


def _struct_defs(text):
    """(body, name, is_union) of each `typedef struct/union ... { body } name;`
    and each `struct/union tag { body };` (named by its tag and by the names a
    `typedef struct tag name;` gives it), nesting allowed."""
    tags = {}
    for m in TAG_RE.finditer(text):
        tags.setdefault(m.group(1), []).append(m.group(2))
    for m in STRUCT_RE.finditer(text):
        depth, j = 1, m.end()
        while depth and j < len(text):
            depth += {"{": 1, "}": -1}.get(text[j], 0)
            j += 1
        body, union = text[m.end():j - 1], m.group(2) == "union"
        if m.group(1):
            n = re.match(r"\s*(\w+)\s*;", text[j:])
            if n:
                yield body, n.group(1), union
        elif m.group(3) and re.match(r"\s*;", text[j:]):
            for name in [m.group(3)] + tags.get(m.group(3), []):
                yield body, name, union


def _parse_structs(text, structs):
    # enums are ints on the N64; scalar typedefs take their base type's width
    for m in ENUM_RE.finditer(text):
        structs.setdefault(m.group(1), ([(0, 4)], 4, 4))
    for m in SCALAR_RE.finditer(text):
        if m.group(1) in BASE_SIZES and m.group(2) not in BASE_SIZES:
            w = BASE_SIZES[m.group(1)]
            structs.setdefault(m.group(2), ([(0, w)], w, w))
    for _ in range(3):  # a few passes, for structs defined after their users
        for body, name, union in _struct_defs(text):
            body = re.sub(r"//[^\n]*|/\*.*?\*/", "", body, flags=re.S)
            body = re.sub(r"\b(?:unsigned\s+|signed\s+)?long\s+long(?:\s+int)?\b", "s64", body)
            ptrs = []
            lay = _layout(body, structs, union, None if union else ptrs)
            if lay:
                structs[name] = lay
                if ptrs:
                    structs[("ptr", name)] = ptrs


def c_structs():
    """Labels whose C declaration is a struct (or an array of one), and the
    targets of struct pointer tables: label -> (fields, size, is_array).
    Header structs are global; a .c file's own win there."""
    srcs = list(c_sources())
    glob = {}
    for is_h, text, _ in srcs:
        if is_h:
            _parse_structs(text, glob)
    labels = {}
    tables = {}
    bad = set()
    global LABEL_PTRS
    decl = re.compile(r"^\s*(?:extern\s+)?(?:const\s+)?(\w+)\s+(\w+)\s*((?:\[[^\]]*\]\s*)*);", re.M)
    ptrs = re.compile(r"^\s*(?:extern\s+)?(?:const\s+)?(\w+)\s*\*\s*(\w+)\s*\[[^\]]*\]\s*;", re.M)
    for is_h, text, rename in srcs:
        structs = glob
        if not is_h:
            structs = dict(glob)
            _parse_structs(text, structs)
        for m in decl.finditer(text):
            lay = structs.get(m.group(1))
            if not lay:
                continue
            name = rename.get(m.group(2), m.group(2))
            val = (tuple(lay[0]), lay[1], bool(m.group(3).strip()))
            if labels.setdefault(name, val) != val:
                bad.add(name)
            if m.group(1) in ("uSprite", "uSprite_t"):
                SPRITE_LABELS.add(name)
            if ("ptr", m.group(1)) in structs:
                LABEL_PTRS.setdefault(name, (lay[1], _ptr_tree(m.group(1), structs, 4)))
        for m in ptrs.finditer(text):
            lay = structs.get(m.group(1))
            if lay:
                tables.setdefault(rename.get(m.group(2), m.group(2)), (tuple(lay[0]), lay[1], True))
    for b in bad:
        del labels[b]
        LABEL_PTRS.pop(b, None)
    return labels, tables


# label -> (element size, [(offset, pointee layout, pointee's own pointer fields)])
LABEL_PTRS = {}
SPRITE_LABELS = set()  # labels declared uSprite: their images are typed by SourceImageBitSize


def sprite_images(srcs, widths):
    """uSprite's SourceImagePointer is void *: give each image the width of its
    pixels (SourceImageBitSize at +0xF: 4/8-bit bytes, 16-bit shorts), or the
    images come out as words and every 4 pixels are reversed."""
    for src in srcs:
        label, data = None, []
        rows = []
        for line in open(src):
            m = re.match(r"\s*[dg]label\s+(\S+)", line)
            if m:
                if label in SPRITE_LABELS:
                    rows.append((label, data))
                label, data = m.group(1), []
                continue
            m = re.match(r"\s*/\*.*\*/\s*\.(word|short|half|byte)\s+(\S+)", line)
            if m and label in SPRITE_LABELS:
                n = {"word": 4, "short": 2, "half": 2, "byte": 1}[m.group(1)]
                try:
                    v = int(m.group(2), 0)
                    data += [("b", b) for b in (v & ((1 << 8 * n) - 1)).to_bytes(n, "big")]
                except ValueError:
                    data += [("s", m.group(2))] + [("s", None)] * (n - 1)
        if label in SPRITE_LABELS:
            rows.append((label, data))
        for label, data in rows:
            for i in range(0, len(data) - 0x17, 0x18):
                img, size = data[i], data[i + 0xF]
                if img[0] == "s" and img[1] and size[0] == "b" and size[1] <= 2:
                    widths.setdefault(img[1], 2 if size[1] == 2 else 1)


def _ptr_tree(typ, structs, depth):
    """[(offset, layout of T, T's own tree)] for each `T *field` of struct typ."""
    if depth == 0:
        return []
    return [(o, structs[t], _ptr_tree(t, structs, depth - 1)) for o, t in structs.get(("ptr", typ), [])]


def follow_ptrs(srcs, structs):
    """Type the tables that typed structs point to (`T *field`), and the tables
    those point to in turn: they are often unnamed in the C. A pointer into
    the middle of a label (splat merged two tables) becomes an alias there.
    Returns label -> {offset: layout} for those."""
    at, words, ends = {}, {}, {}
    for src in srcs:
        label, off = None, 0
        for line in open(src):
            m = re.match(r"\s*[dg]label\s+(\S+)", line)
            if m:
                label, off = m.group(1), 0
                words[label] = {}
                continue
            m = re.match(r"\s*/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\b.*\*/\s*\.(word|short|half|byte)\s+(\S+)", line)
            if not m or label is None:
                continue
            at.setdefault(int(m.group(1), 16), (label, off))
            if m.group(2) == "word":
                words[label][off] = m.group(3)
            off += {"word": 4, "short": 2, "half": 2, "byte": 1}[m.group(2)]
            ends[label] = off
    by_name = {lab: a for a, (lab, o) in at.items() if o == 0}
    inner = {}
    todo = [(label, 0, size, ptrs) for label, (size, ptrs) in LABEL_PTRS.items()]
    seen = set()
    while todo:
        label, base, size, ptrs = todo.pop()
        w = words.get(label, {})
        n = (ends.get(label, 0) - base) // size
        for i in range(n):
            for off, lay, sub in ptrs:
                sym = w.get(base + i * size + off)
                if not sym or sym.startswith("0x"):
                    continue
                a = int(sym[4:], 16) if sym.startswith("ptr_") else by_name.get(sym)
                if a is None or a not in at:
                    continue
                tl, to = at[a]
                if (tl, to) in seen:
                    continue
                seen.add((tl, to))
                if to == 0:
                    if tl in structs:
                        continue
                    structs[tl] = (tuple(lay[0]), lay[1], True)
                else:
                    inner.setdefault(tl, {})[to] = (tuple(lay[0]), lay[1], True)
                if sub:
                    todo.append((tl, to, lay[1], sub))
    return inner


def _items(d, arg):
    """A data directive as a big-endian byte list; symbol words become
    ('sym', name) followed by three None."""
    out = []
    if d == ".space":
        return [0] * int(arg, 0)
    if d in (".float", ".double"):
        fmt = ">f" if d == ".float" else ">d"
        for a in arg.split(","):
            out += list(struct.pack(fmt, float(a)))
        return out
    w = {".word": 4, ".short": 2, ".half": 2, ".byte": 1}[d]
    for a in arg.split(","):
        a = a.strip()
        if a in NUMERIC_PINS:
            # relocdata.py's scan took a value like 0x02000000 for a pointer; a
            # name pinned below KSEG0 is a number, and gets the field's layout
            a = NUMERIC_PINS[a]
        if re.fullmatch(r"-?(0x[0-9A-Fa-f]+|\d+)", a):
            v = int(a, 0) & ((1 << (8 * w)) - 1)
            out += [(v >> (8 * (w - 1 - i))) & 0xFF for i in range(w)]
        elif w == 4:
            out += [("sym", "0" if a.startswith(".L") else a), None, None, None]
        else:
            raise ValueError(a)
    return out


def _rest_as_words(data, out, elem_start, labels):
    """emit_struct's fallback: bytes from elem_start on as N64 words, as an
    untyped label gets them; None if that can't be done either."""
    i, n = elem_start
    out = out[:n]
    if i % 4:
        return None
    while i < len(data):
        if i in labels:
            out.append(".globl %s\n.type %s, @object\n%s:" % (labels[i], labels[i], labels[i]))
        if any(i < o < i + 4 for o in labels):
            return None
        chunk = data[i:i + 4]
        if isinstance(chunk[0], tuple):
            out.append(".long %s" % chunk[0][1])
        elif len(chunk) == 4 and all(isinstance(b, int) for b in chunk):
            out.append(".long 0x%X" % ((chunk[0] << 24) | (chunk[1] << 16) | (chunk[2] << 8) | chunk[3]))
        elif all(isinstance(b, int) for b in chunk):
            out.extend(".byte 0x%X" % b for b in chunk)
        else:
            return None
        i += len(chunk)
    return out


def emit_struct(data, fields, size, is_array, inner=None):
    """Bytes of a struct-typed label, each field at its width (native order).
    An array repeats the struct; a single struct's bytes past its last field
    continue that field (a variable-length tail like `s16 images[1]`). inner
    maps byte offsets to labels inside the data (see convert()).
    An array label can run on into unrelated data that splat left unlabelled
    (D_80748FE8: a pointer lands on a 16-bit field): from the first element that
    doesn't fit, the rest keeps the plain word layout."""
    inner = dict(inner or {})
    labels = dict(inner)
    elem_start = (0, 0)  # (byte offset, len(out)) of the current array element
    # A symbol word where the type has no 4-byte field is data that relocdata.py
    # took for a pointer (D_80000000: the bytes 80 00 00 00 of an s8 table): its
    # pinned number goes in byte by byte.
    starts4 = set()
    for o, w in fields:
        if w == 4:
            starts4.add(o)
    data = list(data)
    for t, item in enumerate(data):
        if isinstance(item, tuple) and item[1] in PIN_NUMBERS:
            if ((t % size) if is_array else t) not in starts4:
                v = PIN_NUMBERS[item[1]]
                data[t:t + 4] = [(v >> 24) & 0xFF, (v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF]
    widths = {}
    for o, w in fields:
        widths[o] = w
    last_o, last_w = fields[-1]
    out = []
    i = 0
    while i < len(data):
        if is_array and i % size == 0:
            elem_start = (i, len(out))
        if i in inner:
            name = inner.pop(i)
            out.append(".globl %s\n.type %s, @object\n%s:" % (name, name, name))
        if is_array:
            w = widths.get(i % size, 1)
        elif i >= last_o:
            w = last_w if (i - last_o) % last_w == 0 else 1
        else:
            w = widths.get(i, 1)
        if i + w > len(data):
            w = 1
        if any(i < o < i + w for o in inner):
            return _rest_as_words(data, out, elem_start, labels) if is_array else None  # a label inside a field
        chunk = data[i:i + w]
        if isinstance(chunk[0], tuple):
            if w != 4:
                return _rest_as_words(data, out, elem_start, labels) if is_array else None
            out.append(".long %s" % chunk[0][1])
        elif any(not isinstance(b, int) for b in chunk):
            return _rest_as_words(data, out, elem_start, labels) if is_array else None
        else:
            v = 0
            for b in chunk:
                v = (v << 8) | b
            out.append("%s 0x%X" % ({1: ".byte", 2: ".short", 4: ".long", 8: ".quad"}[w], v))
        i += w
    return out


def split_word(arg, width):
    """A .word list as big-endian bytes (.byte) or halves (.short)."""
    vals = []
    for a in arg.split(","):
        v = int(a.strip(), 0) & 0xFFFFFFFF
        if width == 1:
            vals += [(v >> 24) & 0xFF, (v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF]
        else:
            vals += [(v >> 16) & 0xFFFF, v & 0xFFFF]
    return "%s %s" % (".byte" if width == 1 else ".short", ", ".join("0x%X" % x for x in vals))


def _alias_fields(n, base, aliases):
    """Per-field layout of an n-byte label: base (fields, size, is_array)
    repeated, overridden from each alias's offset to the next alias by the
    alias's own layout. Bytes left without a field are single bytes."""
    fw = [0] * n
    fields, size, is_array = base
    reps = (n + size - 1) // size if is_array else 1
    for r in range(reps):
        for o, w in fields:
            if r * size + o < n:
                fw[r * size + o] = w
    aliases = sorted(aliases)
    for k, (ao, lay) in enumerate(aliases):
        aend = aliases[k + 1][0] if k + 1 < len(aliases) else n
        if not 0 <= ao < n:
            continue
        for i in range(max(0, ao - 8), ao):  # a base field running into the alias
            if fw[i] and i + fw[i] > ao:
                for j in range(i, ao):
                    fw[j] = 1
        for i in range(ao, aend):
            fw[i] = 0
        afields, asize, aarray = lay
        areps = (aend - ao + asize - 1) // asize if aarray else 1
        for r in range(areps):
            for o, w in afields:
                i = ao + r * asize + o
                if i + w <= aend:
                    fw[i] = w
    i = 0
    while i < n:  # fill holes left by the overrides
        if fw[i] == 0:
            fw[i] = 1
        if i + fw[i] > n:
            fw[i] = 1
        nxt = i + fw[i]
        for j in range(i + 1, min(nxt, n)):
            if fw[j]:  # a later field starts inside this one: split into bytes
                fw[i] = 1
                nxt = i + 1
                break
        i = nxt
    out = []
    i = 0
    while i < n:
        out.append((i, fw[i]))
        i += fw[i]
    return out


BSS_SUBS = {}  # BSS label -> (containing label, offset): set by bss_sublabels()


def bss_sublabels(srcs, widths):
    """A BSS label inside a wider C scalar (or scalar array) is a piece of it the asm addressed:
    D_8076A0AA, the s16 low half of `Maps current_map` at 8076A0A8. On a little-endian host that
    half is at +0, not +2, so the label goes there. (Data labels go through find_aliases.)"""
    words = c_word_widths()
    enums = set()
    for _, text, _ in c_sources():
        for m in re.finditer(r"typedef\s+enum\s+\w*\s*\{[^}]*\}\s*(\w+)\s*;", text, re.S):
            enums.add(m.group(1))
    for _, text, rename in c_sources():
        for e in enums:
            for m in re.finditer(r"^\s*(?:extern\s+)?(?:static\s+)?%s\s+(\w+)\s*;" % e, text, re.M):
                words.setdefault(rename.get(m.group(1), m.group(1)), 4)

    def size(lab):
        return widths.get(lab) or words.get(lab)

    for src in srcs:
        if not src.endswith(".bss.s"):
            continue
        labs = []
        pend = None
        for line in open(src):
            m = re.match(r"\s*[dg]label\s+(\S+)", line)
            if m:
                pend = m.group(1)
                continue
            c = re.search(r"/\*\s*(?:[0-9A-F]+\s+)?(80[0-9A-F]{6})\b", line)
            if c and pend:
                labs.append((int(c.group(1), 16), pend))
                pend = None
        labs.sort()
        for i, (a, lab) in enumerate(labs):
            csz = size(lab)
            if not csz or csz < 2 or lab in BSS_SUBS:
                continue
            for b, sub in labs[i + 1:]:
                if b >= a + csz:
                    break
                ssz = size(sub)
                off = csz - (b - a) - ssz if ssz else -1
                if off >= 0 and ssz < csz:
                    BSS_SUBS[sub] = (lab, off)


def convert(src, dst, widths, addrs, structs, c_names=frozenset(), aliases=None):
    """addrs collects each label's N64 address, from splat's comments; the
    returned value is where the file's last .space ends. aliases: label ->
    [(offset, layout)] for C names that point inside a label (see main())."""
    aliases = aliases or {}
    forced = None  # the aliases of the label in cur, when they forced it into struct mode
    # A label named for an address below where splat put it (D_80752D4E before the
    # word at 80752D50): the N64 pins it to its name, so on the PC it goes there too.
    early = {}
    pend = None
    for line in open(src):
        m = re.match(r"\s*[dg]label\s+(\S+)", line)
        if m:
            pend = m.group(1)
            continue
        c = re.search(r"/\*\s*(?:[0-9A-F]+\s+)?(80[0-9A-F]{6})\b", line)
        if c and pend:
            n = re.search(r"_([0-9A-F]{8})$", pend)
            if n and 0 < int(c.group(1), 16) - int(n.group(1), 16) < 4:
                early[pend] = int(c.group(1), 16) - int(n.group(1), 16)
            pend = None
    end = 0
    out = []
    width = 4
    pending = None
    cur = None  # (label, fields, size, items, raw lines) while in a struct-typed label
    # A struct array runs on through the labels after it that no C names: splat
    # starts a label wherever the original asm addressed a field (MapSongData's
    # song and sfx bytes), and those labels are only used by asm the PC build
    # doesn't have. inner: their offsets; sizes: .size lines held until the end.
    inner = {}
    sizes = []

    def flush():
        nonlocal cur, inner, sizes, forced
        if cur:
            name, fields, size, is_array, data, raw = cur
            if forced is not None and data is not None and data:
                sh = early.get(name, 0)  # alias offsets count from the label's name, the data from its first word
                fields = _alias_fields(len(data), (fields, size, is_array), [(o - sh, l) for o, l in forced])
                size, is_array = len(data), True
            lines = emit_struct(data, fields, size, is_array, inner) if data is not None else None
            if lines is None:
                print("pc_data: %s: struct layout doesn't fit, kept as is" % name, file=sys.stderr)
                lines = raw
            out.extend(lines)
        out.extend(sizes)
        cur = None
        forced = None
        inner = {}
        sizes = []

    for line in open(src):
        c = re.search(r"/\*\s*(?:[0-9A-F]+\s+)?(80[0-9A-F]{6})\b", line)
        if c and pending is not None:
            addrs[pending] = int(c.group(1), 16)
            pending = None
        sp = re.search(r"\.space\s+(0x[0-9A-Fa-f]+|\d+)", line)
        if c and sp:
            end = max(end, int(c.group(1), 16) + int(sp.group(1), 0))
        line = re.sub(r"/\*.*?\*/", "", line).strip()
        if not line or line.startswith((".include", ".set ")):
            continue
        m = re.match(r"(dlabel|glabel|jlabel)\s+(\S+)", line)
        if m:
            if (cur and forced is None and cur[3] and cur[4] is not None and m.group(2) not in c_names
                    and m.group(2) not in aliases and m.group(2) not in early
                    and m.group(2) not in structs and m.group(2) not in widths
                    and len(cur[4]) % cur[2] in [o for o, _ in cur[1]]):
                inner[len(cur[4])] = m.group(2)
                cur[5].append(".globl %s\n.type %s, @object\n%s:" % (m.group(2), m.group(2), m.group(2)))
                pending = m.group(2)
                continue
            flush()
            if m.group(2) in aliases:
                lab = m.group(2)
                if lab in structs and lab not in widths:
                    base = structs[lab]
                else:
                    w = widths.get(lab, 4)
                    base = ([(0, w)], w, True)
                cur = (lab, base[0], base[1], base[2], [], [])
                forced = aliases[lab]
            elif m.group(2) in structs and m.group(2) not in widths:
                fields, size, is_array = structs[m.group(2)]
                cur = (m.group(2), fields, size, is_array, [], [])
            if m.group(2) in BSS_SUBS:
                cont, off = BSS_SUBS[m.group(2)]
                out.append(".globl %s\n.type %s, @object\n.set %s, %s + %d" % (m.group(2), m.group(2), m.group(2),
                                                                           cont, off))
            elif m.group(2) in early:
                out.append(".globl %s\n.type %s, @object\n.set %s, . - %d" % (m.group(2), m.group(2), m.group(2),
                                                                          early[m.group(2)]))
            else:
                out.append(".globl %s\n.type %s, @object\n%s:" % (m.group(2), m.group(2), m.group(2)))
            width = widths.get(m.group(2), 4)
            pending = m.group(2)
            continue
        if cur and line.startswith(".size"):
            sizes.append(line)
            continue
        if not re.match(r"\.(word|short|half|byte|float|double|space)\b", line):
            flush()
        if line.startswith(".section"):
            sec = line.split()[1].rstrip(",")
            out.append(".section %s" % sec + (', "aw", @nobits' if sec == ".bss" else ""))
            out.append(".p2align 4")  # segments are 16-aligned on the N64
            continue
        if line.startswith(".align"):
            out.append(".p2align %s" % line.split()[1])
            continue
        if line.startswith(".size"):
            out.append(line)
            continue
        m = re.match(r"(\.\w+)\s*(.*)", line)
        if not m or m.group(1) not in DIRECTIVES:
            sys.exit("%s: unhandled: %s" % (src, line))
        d, arg = m.groups()
        if cur:
            raw = cur[5]
            raw.append("%s %s" % (DIRECTIVES[d], ", ".join("0" if a.strip().startswith(".L") else a.strip() for a in arg.split(","))) if d == ".word" else "%s %s" % (DIRECTIVES[d], arg))
            if cur[4] is not None:
                try:
                    cur[4].extend(_items(d, arg))
                except ValueError:
                    cur = cur[:4] + (None, raw)
            continue
        if d == ".word" and width < 4 and re.fullmatch(r"[\s,0-9A-Fa-fx-]+", arg):
            out.append(split_word(arg, width))
            continue
        if d == ".short" and width == 1 and re.fullmatch(r"[\s,0-9A-Fa-fx-]+", arg):
            vals = [int(a.strip(), 0) & 0xFFFF for a in arg.split(",")]
            out.append(".byte " + ", ".join("0x%X, 0x%X" % (v >> 8, v & 0xFF) for v in vals))
            continue
        if d == ".word":
            arg = ", ".join("0" if a.strip().startswith(".L") else a.strip() for a in arg.split(","))
        out.append("%s %s" % (DIRECTIVES[d], arg))
    flush()
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    open(dst, "w").write("\n".join(out) + "\n")
    return end


SEGMENTS = ("dk64_boot", "global_asm", "multiplayer", "minecart", "bonus", "race", "critter", "boss",
            "jetpac", "menu", "arcade")
RAM_TOP = 0x80800000


def resolve_ram(name, v, seg_addrs):
    """A pin to a RAM address as label + offset in its own segment's data. The
    overlays share addresses, so the segment comes from the name, or from the
    address for global_asm and dk64_boot."""
    m = re.match(r"(?:D|func)_(%s)_" % "|".join(SEGMENTS), name)
    seg = m.group(1) if m else ("global_asm" if v >= 0x805FB300 else "dk64_boot" if v < 0x80024000 else None)
    if seg is None or seg not in seg_addrs:
        return None
    best = None
    for label, a in seg_addrs[seg].items():
        if a <= v and (best is None or a > best[1]):
            best = (label, a)
    if best is None:
        return None
    return best[0] if v == best[1] else "%s + 0x%X" % (best[0], v - best[1])


def pins(dst, defined, seg_addrs, top_name, top_start):
    vals = sym_pins()
    for k in defined:
        vals.pop(k, None)
    for k, v in list(vals.items()):
        if re.fullmatch(r"0x80[0-7][0-9A-Fa-f]{5}", v) and int(v, 16) >= 0x80000400 and not k.startswith("func_"):
            a = int(v, 16)
            if a >= top_start:
                vals[k] = "%s + 0x%X" % (top_name, a - top_start)
            else:
                r = resolve_ram(k, a, seg_addrs)
                if r is not None:
                    vals[k] = r
    # Same rule as import_fn.py cmd_obj: offsets and second names go via __imp_.
    for dirpath, _, files in os.walk(os.path.join(ROOT, "imported")):
        for fn in sorted(files):
            if not fn.endswith(".syms"):
                continue
            seen = set()
            for line in open(os.path.join(dirpath, fn)):
                f = line.split()
                if line.startswith(("#", "@")) or len(f) < 2:
                    continue
                their, our = f[0], f[1]
                if "+" in our or our in seen:
                    vals["__imp_" + their] = our
                seen.add(our)
    with open(dst, "w") as f:
        for k, v in vals.items():
            if k.startswith("__imp_"):
                # an imported object defines these itself (weak, zero copies of
                # the data its function uses); PROVIDE would leave that copy in
                # place, an assignment overrides it with the real data
                f.write("%s = %s;\n" % (k, v))
            else:
                f.write("PROVIDE(%s = %s);\n" % (k, v))


def find_aliases(srcs, pinned, widths, structs):
    """label -> [(offset, layout)] for the C names that point inside a data
    label: pins `X = LABEL + 0xN` (undefined_syms_rel.txt), absolute pins
    into a label, and imported names renamed to `LABEL+0xN`. A label's bytes
    are laid out by its own type except where such a name's type says
    otherwise (D_80744520: an s8 inside the s16 D_80744518)."""
    words = c_word_widths()

    def layout(name):
        if name in structs and name not in widths:
            return structs[name]
        w = widths.get(name) or words.get(name)
        return ([(0, w)], w, True) if w else None

    label_addr = {}  # (segment, label) -> address
    for src in srcs:
        if src.endswith(".bss.s"):
            continue
        seg = os.path.relpath(src, os.path.join(ROOT, "asm", "data")).split(os.sep)[0]
        pend = None
        for line in open(src):
            m = re.match(r"\s*[dg]label\s+(\S+)", line)
            if m:
                pend = m.group(1)
                continue
            c = re.search(r"/\*\s*[0-9A-F]+\s+(80[0-9A-F]{6})\b", line)
            if c and pend:
                label_addr[(seg, pend)] = int(c.group(1), 16)
                pend = None
    by_seg = {}
    for (seg, lab), a in label_addr.items():
        by_seg.setdefault(seg, []).append((a, lab))
    for v in by_seg.values():
        v.sort()
    labels = {lab for _, lab in label_addr}

    found = {}

    def add(lab, off, name):
        lay = layout(name)
        if lay and lab in labels and off > 0:
            found.setdefault(lab, {})[off] = lay

    for name, v in pinned.items():
        m = re.fullmatch(r"(\w+)\s*\+\s*(0x[0-9A-Fa-f]+|\d+)", v)
        if m:
            add(m.group(1), int(m.group(2), 0), name)
            continue
        if re.fullmatch(r"0x80[0-7][0-9A-Fa-f]{5}", v):
            a = int(v, 16)
            sm = re.match(r"(?:D|func)_(%s)_" % "|".join(SEGMENTS), name)
            seg = sm.group(1) if sm else ("global_asm" if a >= 0x805FB300 else "dk64_boot" if a < 0x80024000 else None)
            lst = by_seg.get(seg, [])
            import bisect
            i = bisect.bisect_right(lst, (a, "\uffff")) - 1
            if i >= 0 and i + 1 < len(lst) and lst[i][0] < a < lst[i + 1][0]:
                add(lst[i][1], a - lst[i][0], name)
    for name in list(widths) + list(structs):  # imported names renamed to LABEL+0xN
        m = re.fullmatch(r"(\w+)\s*\+\s*(0x[0-9A-Fa-f]+|\d+)", name)
        if m:
            add(m.group(1), int(m.group(2), 0), name)
    return {lab: sorted(v.items()) for lab, v in found.items()}


def main():
    out_dir = sys.argv[1]
    defined = set()
    widths, pointees = c_widths()
    structs, tables = c_structs()
    seg_addrs = {}
    top_start = 0
    srcs = []
    for dirpath, _, files in os.walk(os.path.join(ROOT, "asm", "data")):
        for fn in sorted(files):
            if fn.endswith(".s"):
                srcs.append(os.path.join(dirpath, fn))
    pointee_widths(srcs, widths, pointees, structs, tables)
    inner = follow_ptrs(srcs, structs)
    sprite_images(srcs, widths)
    pinned = sym_pins()
    for k, v in pinned.items():
        if re.fullmatch(r"0x[0-9A-Fa-f]+", v):
            PIN_NUMBERS[k] = int(v, 16)
            if int(v, 16) < 0x80000000:
                NUMERIC_PINS[k] = v
    aliases = find_aliases(srcs, pinned, widths, structs)
    bss_sublabels(srcs, widths)
    for lab, offs in inner.items():
        have = dict(aliases.get(lab, []))
        for off, lay in offs.items():
            have.setdefault(off, lay)
        aliases[lab] = sorted(have.items())
    c_names = set()
    for _, text, rename in c_sources():
        for w in re.findall(r"\b[A-Za-z_]\w*\b", text):
            c_names.add(rename.get(w, w))
    for src in sorted(srcs):
        rel = os.path.relpath(src, os.path.join(ROOT, "asm", "data"))
        seg = rel.split(os.sep)[0]
        end = convert(src, os.path.join(out_dir, rel), widths, seg_addrs.setdefault(seg, {}), structs, c_names,
                      aliases)
        if seg == "global_asm":
            top_start = max(top_start, end)
        defined |= set(re.findall(r"^\s*[dgj]label\s+(\S+)", open(src).read(), re.M))
    # Past global_asm's BSS, up to the 8 MB ceiling: buffers the game uses by address.
    with open(os.path.join(out_dir, "ram_top.s"), "w") as f:
        f.write(".section .bss, \"aw\", @nobits\n.p2align 4\n.globl pc_ram_top\npc_ram_top:\n.space 0x%X\n"
                % (RAM_TOP - top_start))
    pins(os.path.join(out_dir, "pins.ld"), defined, seg_addrs, "pc_ram_top", top_start)


if __name__ == "__main__":
    main()
