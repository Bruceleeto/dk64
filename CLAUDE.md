# DK64 decomp → native port

Goal: a Dreamcast port of Donkey Kong 64, verified on Linux first. Byte-matching is
being abandoned; the bar is now "behaves identically", not "assembles identically".

The blueprint is how Diddy Kong Racing was done (`../Diddy-Kong-Racing`, which was
~95% decompiled at the start):

1. Get the decomp to 100% C and running correctly on an N64 emulator (ares).
2. Same, but built with gcc only: no IDO, no asm.
3. Linux port (32-bit, SDL2 + OpenGL, OS reimplementation, HLE audio).
4. Dreamcast port (KallistiOS, PVR textures, native render path, AICA audio).

DK64 starts further back than DKR did: ~71% matched.

## Building

```sh
# one-time
python3 -m venv .venv
.venv/bin/pip install -r requirements.txt
# baserom.us.z64 = "Donkey Kong 64 (USA).n64" byte-swapped to big-endian
# sha1 cf806ff2603640a748fca5026ded28802f1f4a50

source .venv/bin/activate
make -j$(nproc)                  # matching: byte-compare + playable ROM == baserom
make -j$(nproc) NON_MATCHING=1   # builds the C in #ifndef NONMATCHING/#else blocks
```

Toolchain: IDO 5.3 (`ido/ido5.3_recomp`) via asm-processor, `mips-linux-gnu-*`
binutils, gcc 14.2 in `/usr/local/bin` (do not install Ubuntu's `gcc-mips-linux-gnu`),
gzip 1.2.4 built from `tools/gzip-1.2.4` by the Makefile.

### The two ROMs (important)

- `build/us/donkeykong64.us.uncompressed.z64` is **only for byte comparison**. It is
  the original ROM plus decompressed copies of the overlays appended at
  0x2000000; its boot loader still inflates the ORIGINAL compressed overlays, so
  running it does not run our global_asm/menu/race/... code.
- `build/us/donkeykong64.us.z64` is the **playable ROM**, made by
  `tools/build_rom.py`: our header/boot/dk64_boot in their original slot, every
  overlay compressed as gzip(code)+gzip(data) padded to 0x10 (gzip 1.2.4 `-9 -n`
  reproduces the originals byte for byte), assets left at their original offsets,
  header checksum fixed (`tools/n64crc.py`, CIC-6105). A matching build must come
  out identical to `baserom.us.z64`; the tool checks this.
- The original overlay region (0x113F0-0x101A40) has 0 bytes spare. In a
  NON_MATCHING build, overlays that no longer fit go after the end of the base
  ROM, and the boot loader C reads their bounds from `gOverlayRomTable`, which
  `build_rom.py` patches.

### Shiftability (solved; keep it that way)

Functions must be able to grow or move without breaking the game. A uniformly
padded build (`NMPAD=1`) runs identically to an unpadded one. What made that work,
and what to look for if a shifted build breaks again:

- **Absolute pins.** `undefined_syms_auto/funcs_auto` pin names to numbers, which
  win over the real labels. `tools/relocdata.py` (run by the Makefile after
  splat) removes pins for names that asm labels define. `tools/relsyms.py`
  rewrites the remaining global_asm pins as `anchor + offset` into
  `undefined_syms_rel.txt`. Regenerate it after layout-relevant changes:
  empty the file, build matching and NON_MATCHING, save both ELFs, run
  `python3 tools/relsyms.py MATCHING.elf NONMATCHING.elf > undefined_syms_rel.txt`,
  then re-verify that the matching build still matches.
- **Raw pointers in splat data.** relocdata.py rewrites the 1783 sites listed in
  `tools/relocdata_ptrs.txt` as `.word ptr_X` (`undefined_syms_ptr.txt`). Rescan
  with `relocdata.py --scan MATCHING.elf`.
- **Literal addresses.** These turn up in splat asm (`lui (0x807xxxxx >> 16)`,
  which relocdata.py turns into `%hi/%lo`), in C (`(T *)0x807FDC80` must
  become a symbol) and in hasm.
- **Anti-tamper.** The game sums its own code words and misbehaves on a
  mismatch, so any shift trips these checks. NON_MATCHING builds skip all
  three: `8060AC7C` (freezes `object_timer` at 0, which was the logo hang),
  Candy's shop in `menu/code_1AF0.c`, and Army Dillo `800254D0` (both patch
  code). For asm this is the `beq_tamper` macro in `include/prelude.s`
  (`--defsym NONMATCHING=1`); relocdata.py applies it.
- Still hard-coded: overlay ROM offsets (`D_1050`, ...; handled by
  build_rom.py), the overlay RAM bounds in `func_global_asm_805FB300`, and the
  `0x805FB300` literal in boot (`TODO-shift`). global_asm can grow by only
  ~0xF00 bytes before reaching the 8 MB ceiling at 0x80800000.

### Progress

`make NON_MATCHING=1` prints `tools/port_progress.py`: a function counts as done
once it has C, matching or not (official `make` progress only counts matches).
`tools/port_progress.py -v` lists what's left. Functions with no C exist only as
splat asm extracted from `baserom.us.z64`; the goal is for no code to depend on
the ROM (assets loading from the user's ROM is fine).

## Adding C for a function (phase 1 workflow)

1. Write the C (m2c with `tools/m2ctx.py` context, or import it from the recomp
   patches), wrapped so that it can be switched off individually:
   ```c
   #if !defined(NONMATCHING) || defined(NMOFF_func_x)
   #pragma GLOBAL_ASM("asm/nonmatchings/.../func_x.s")
   #else
   ...C...
   #endif
   ```
   Declarations that other functions' C also needs go *above* the `#if`.
2. `make -j$(nproc)` must still say `matches baserom.us.z64`. The Makefile doesn't
   track headers: after editing `include/`, `find src -name '*.c' -exec touch {} +`.
3. `make -j$(nproc) NON_MATCHING=1`, then `python3 tools/boottest.py --seconds 40
   --step 10`. Good: current_map reaches 0x4C (the menu) by ~20 s and
   object_timer keeps ticking (it resets on map change).
4. If it breaks: `python3 tools/nmbisect.py` finds the culprit function (one at
   a time; rerun after each fix). Then compare its C against the asm line by line.
   Bugs found so far:
   - **Missing prototypes.** IDO promotes float arguments to `double` when
     calling an undeclared function (`80658E8C` in `80630DCC`). Every callee
     needs a prototype in `include/functions.h`.
   - **Wrong struct field types.** `sw` vs `swc1` in the asm tells int from float
     (`Struct807F78C0` in `8065BAA0`).
   - gcc (phase 2) will also exploit UB that IDO tolerated; expect a volatile pass.
5. Before calling the build good, also check that a shifted build boots
   (`NMPAD=1`).

## Testing in ares (do it yourself; never ask the user to run ROMs, never screenshot)

Our ares fork lives at `/home/bruce/Downloads/ares-64`. It has a headless JS
test runner (`test-runner/`, API in `README_JS.md`); the user can rebuild it if
new bindings are needed.

- `build_headless/test-runner/ares-test`: normal build. Bindings I added in
  `test-runner/js-host.cpp`: `read8/16/32(addr)` (RDRAM), `cpuPC()`,
  `cpuReg(n)`, `dumpRdram(path)` (8 MB, big-endian). Build it with
  `cmake --preset linux-headless && cmake --build build_headless --target ares-test`.
- `build_headless_dbg/test-runner/ares-test`: same build with
  `-DARES_ENABLE_DEBUG_TOOLS=ON`, needed for `cpuTraceStart/Stop` (instruction
  traces, 12-byte records; format in README_JS.md).
- `tools/boottest.py [ROM] --elf ELF --seconds N --step S --watch SYM`: boots
  headless with no renderer and prints t, VI, PC (as func+off), ra/a0/s0/sp,
  frame_count, object_timer, current_map and any watched symbols.
- **Finding where two builds diverge:**
  `ares-test tools/xtrace.js ROM out.xtrace 6` for a good and a bad build
  (about 250 MB each for 6 s), then
  `python3 tools/xtrace_diff.py GOOD.elf good.xtrace BAD.elf bad.xtrace`.
  The first lines are the first code only one build ran; read the branch just
  before it. This found the anti-tamper hang.
- Interactive: `ares build/us/donkeykong64.us.z64` (the user looks; no screenshots).

## What's left (as of 2026-12-09, 73.83% with C)

- **Functions with no C:** 323 functions, ~450 KB (`tools/port_progress.py -v`).
  - global_asm has most of them; boss 5 / 29 KB, race 17 / 18 KB, menu 15 / 17 KB,
    bonus 6 / 10 KB, minecart 2 / 6 KB, the rest about 6 KB.
- 21 of the 24 recomp-patch functions are imported and boot-verified. Left:
  `80636FFC`, `80637B6C` (code_36880.c) and `806A370C` (code_A8400.c).
- **Handwritten asm (hasm):** gcc builds use C for all game hasm (`X.hasm.c` next
  to `X.s`, or C under `#ifndef __GNUC__` pragmas). libultra and boot asm
  (`entry.s`, `interrupt`, `exceptasm`, `bcopy`, cache/TLB/COP0 helpers) stays asm,
  as in DKR; the native ports replace that layer.
- **Data:** 38 `data`/`rodata` segments still emitted as asm or bin.

## Using Donkey-Kong-64-Recompiled (`../Donkey-Kong-64-Recompiled`)

N64Recomp output is machine-translated MIPS (`ctx->rN`, emulated RDRAM). It can't
be spliced into a native build; use it as a reference instead.

- `patches/*.c` contain hand-written C for 168 game functions, built with MIPS gcc
  and shipped in the recomp. **24 of them are still unmatched here** (~55 KB), e.g.
  `func_global_asm_80637B6C`, `806BFBF4`, `8065A884`, `806AA304`, `8061DBD4`,
  `80630DCC`, `playCutscene`. Import them, stripping `recomp_*` enhancements
  (interpolation, draw-distance filters).
- The patch files are a map of N64-hardware-dependent areas the port must handle:
  heap/expansion, framebuffer reads, lightning, timing, matrices.
- `DK64Syms/dump.toml`: authoritative function boundaries and sizes, overlays included.
- The recomp can serve as a behavioural reference for comparing runs.

## Plan for phase 1 (the rest)

1. Finish the 3 recomp-patch functions.
2. m2c the rest in batches using the workflow above; boottest after each batch,
   and nmbisect when something breaks.
3. Deeper verification than "boots to the menu": recorded-input runs that
   compare RAM or traces against the matching ROM, and/or a Unicorn harness
   running the original asm and the new C on captured inputs.
4. Turn the extracted data segments and the hasm into C.

## Port notes (phases 3–4)

- **Memory model: host pointers, no fixed mapping** (like OoT `../oot`, commit
  `305e51be5`, and DKR). Under `LINUX`, `OS_K0_TO_PHYSICAL`/`OS_PHYSICAL_TO_K0`
  etc. are identity: the N64 masks (`& 0x1FFFFFFF`) corrupt host pointers. The
  ~22 hard-coded RAM addresses in C (`0x80100000` framebuffers, `0x80280000`
  scratch, heap/overlay bounds; `grep -rE "0x80[0-7][0-9A-F]{5}" src`) become
  real arrays/symbols, which Dreamcast needs anyway. Don't mmap 8 MB at 0x80000000.

- **Graphics:** F3DEX2 (standard), so a stock display-list interpreter fits better
  than DKR's custom F3DDKR one.
- **Overlays:** global_asm at 0x805FB300; menu, race, boss and the others share one
  overlay VRAM. Natively, link everything at once and make the overlay loader a
  no-op; symbol names are unique.
- **Assets:** the biggest job is byte-swapping in the asset loaders. DK64 has far
  more asset types than DKR (maps, models, actor setups, cutscenes, paths,
  collision, text).
- **Reuse from DKR:** `linux/` (reimpl.c, gfx, audio_hle, input) and `dreamcast/`
  (asset pipeline, native renderer, AICAflow audio).
- **Dreamcast:** DK64 needs the 8 MB Expansion Pak, which fits in the Dreamcast's
  16 MB RAM, but the 32 MB ROM doesn't, so assets must stream from disc. Expect to
  need a native render path from the start.
- **gcc vs IDO:** in DKR, switching to gcc exposed undefined behaviour that caused
  hangs and freezes. Expect the same here.
