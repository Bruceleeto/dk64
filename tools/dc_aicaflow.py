#!/usr/bin/env python3
"""DK64's music and sound effects for the Dreamcast's AICA, made the way DKR's are (DKR's
dreamcast/build_aicaflow_*.py): AICAforge's afx_n64 converts every song and every sound from the
ROM's own banks, afx_bank merges the packs the map file lists.

  dc_aicaflow.py ROM AFX_N64 AFX_BANK MAP OUT HEADER

OUT (served to the Dreamcast as /pc/aicaflow) gets:
  music/N.afb, music/N.afm    song N (pointer table 0 file N): its own samples, and its song (intro,
                              then its loop for ever), or music/N.afx, its flow, if it ends
  fallback/N.afb, fallback/controls/N.afx
                              sound N alone, loaded when it is played and no pack holds it
  core.afb, core/N.afx        the sounds MAP's `bank core` line lists, resident from boot
  scenes/M.afb, scenes/M/N.afx
                              the sounds MAP's `scene M` line lists, loaded with map M
HEADER is the C the runtime (dreamcast/audio_aicaflow.c) includes: the packs' sound lists, each
pack's AICA size, and each song's starting tempo, division and whether it loops.

Sound N is entry N of the effect bank's one instrument, numbered from 1 as the game's sound
player numbers them (func_global_asm_80737638 in n_sndplayer.c). Everything here is ROM-derived:
OUT and HEADER belong under build/ or pc/.
"""
import hashlib
import json
import os
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pc_pack import tables, resolve, inflate  # noqa: E402

# The banks' ROM bounds, as globalInit gives gOverlayTable[14..17] (dk64_boot_1050.c). audioInit
# (code_5A50.c) unpacks the .ctl files and leaves the .tbl files raw.
MUSIC_CTL = (0x188AF20, 0x1897860)
MUSIC_TBL = (0x1897860, 0x1A97280)
SFX_CTL = (0x1A97280, 0x1ABCBF0)
SFX_TBL = (0x1ABCBF0, 0x1FED020)


def lz_decode(src, window_bits):
    """DK64's LZSS (lzDecode in src/dk64_boot/dk64_boot_3390.c): a flag bit, then an 8-bit
    literal, or a window offset (window_bits wide, 0 ends) and a length (15 - window_bits wide)."""
    win_mask = (1 << window_bits) - 1
    len_bits = 15 - window_bits + 1
    window = bytearray(1 << window_bits)
    out = bytearray()
    pos = 1
    bit = [0, 0]  # byte index, bit index within it (MSB first)

    def read(n):
        v = 0
        for _ in range(n):
            byte, k = bit
            v = (v << 1) | ((src[byte] >> (7 - k)) & 1)
            bit[1] = k + 1
            if bit[1] == 8:
                bit[0], bit[1] = byte + 1, 0
        return v

    while True:
        if read(1):
            c = read(8)
            out.append(c)
            window[pos] = c
            pos = (pos + 1) & win_mask
            continue
        off = read(window_bits)
        if off == 0:
            return bytes(out)
        n = read(len_bits) + 2
        for i in range(n + 1):
            c = window[(off + i) & win_mask]
            out.append(c)
            window[pos] = c
            pos = (pos + 1) & win_mask


MAP_COUNT = 0x100  # map numbers are bytes (enum Maps, include/enums.h)


def read_map(path):
    core, scenes = [], {}
    for raw in Path(path).read_text().splitlines():
        fields = raw.split('#', 1)[0].split()
        if not fields:
            continue
        kind, values = fields[0], fields[1:]
        if kind == 'bank' and values and values[0] == 'core':
            core = sorted({int(v, 0) for v in values[1:]})
        elif kind == 'scene' and len(values) > 1:
            m = int(values[0], 0)
            if m in scenes or not 0 <= m < MAP_COUNT:
                raise ValueError(f'{path}: scene {m} repeated or out of range')
            scenes[m] = sorted({int(v, 0) for v in values[1:]} - set(core))
        else:
            raise ValueError(f'{path}: bad line: {raw}')
    return core, scenes


def sound_count(ctl):
    bank = struct.unpack_from('>I', ctl, 4)[0]
    inst = struct.unpack_from('>I', ctl, bank + 12)[0]
    return struct.unpack_from('>h', ctl, inst + 14)[0]


def align(v):
    return (v + 31) & ~31


def aica_bytes(afb, flows):
    """What a bank and its flows take in AICA RAM (DKR's aica_bytes)."""
    magic, version, _, _, data_at, data_bytes, total, _ = struct.unpack_from('<8I', afb)
    if (magic, version, total, data_at) != (0x00424641, 1, len(afb), 32):
        raise ValueError('bad AFB')
    size = align(data_bytes)
    for flow in flows:
        head = struct.unpack_from('<6I', flow)
        if head[2] != len(flow):
            raise ValueError('bad AFX or AFM')
        size += align(head[5])  # the image an AFX or AFM uploads (a song may also take a runtime block)
    return size


def song_timing(seq):
    """A CSeq's tempo at its start (microseconds per beat: the first tempo event of track 0) and
    its division (ticks per beat). The game reads and scales the tempo (sfxSetChannelTempo), and
    its channel fades (controller 0xFF, n_csplayer.c) step once every 100 ticks."""
    if len(seq) < 0x44:
        return 0, 0
    division = struct.unpack_from('>I', seq, 0x40)[0]
    offsets = [struct.unpack_from('>I', seq, 4 * i)[0] for i in range(16)]
    start = offsets[0]
    end = min([o for o in offsets[1:] if o > start] + [len(seq)])
    at = seq.find(b'\xff\x51', start, end)  # a compact sequence's tempo has no length byte
    tempo = (seq[at + 2] << 16 | seq[at + 3] << 8 | seq[at + 4]) if at >= 0 else 500000
    return tempo, division


def run(cmd):
    subprocess.run([str(c) for c in cmd], check=True, stdout=subprocess.DEVNULL)


def convert_song(task):
    """A song that loops for ever becomes an AFM (its intro, then its loop for ever), one that
    ends an AFX; each with the AFB of its own samples."""
    author, src, out, i = task
    afx = out / 'music' / f'{i}.afx'
    for ext in ('.afx', '.afm', '.afb', '.afc', '.afv'):
        afx.with_suffix(ext).unlink(missing_ok=True)
    run((author, src / 'music.ctl', src / 'music.tbl', src / 'songs.s1', i, afx))
    for side in ('.afc', '.afv'):  # seek indexes and visuals: the runtime has no use for them
        afx.with_suffix(side).unlink(missing_ok=True)
    flow = afx.with_suffix('.afm') if afx.with_suffix('.afm').exists() else afx
    return aica_bytes(afx.with_suffix('.afb').read_bytes(), [flow.read_bytes()]), flow.suffix == '.afm'


def convert_sound(task):
    author, src, out, n = task
    tmp = out / 'fallback' / f'.{n}.afx'
    run((author, '--sfx', src / 'sfx.ctl', src / 'sfx.tbl', n, tmp))
    tmp.with_suffix('.afb').replace(out / 'fallback' / f'{n}.afb')
    tmp.replace(out / 'fallback' / 'controls' / f'{n}.afx')
    return aica_bytes((out / 'fallback' / f'{n}.afb').read_bytes(),
                      [(out / 'fallback' / 'controls' / f'{n}.afx').read_bytes()])


def write_pack(merger, out, name, ids):
    """Merges the listed sounds' fallback flows into one bank (afx_bank keeps their encoded samples)."""
    afb = out / f'{name}.afb'
    controls = afb.with_suffix('')
    controls.mkdir(parents=True, exist_ok=True)
    for old in controls.glob('*.afx'):
        old.unlink()
    raw = out / '.packraw'
    raw.mkdir(exist_ok=True)
    flows = []
    for n in ids:  # afx_bank takes the flows next to their banks
        for ext in ('.afb', '.afx'):
            src = out / 'fallback' / (f'{n}.afb' if ext == '.afb' else f'controls/{n}.afx')
            (raw / f'{n}{ext}').write_bytes(src.read_bytes())
        flows.append(raw / f'{n}.afx')
    run((merger, '--merge', afb, controls, *flows))
    return aica_bytes(afb.read_bytes(), [(controls / f'{n}.afx').read_bytes() for n in ids])


def c_array(ctype, name, values):
    return f'static const {ctype} {name}[] = {{\n    ' + ', '.join(map(str, values or [0])) + '\n};\n'


def main():
    rom_path, author, merger, map_path, out, header = sys.argv[1:7]
    author, merger, out, header = Path(author).resolve(), Path(merger).resolve(), Path(out), Path(header)
    rom = open(rom_path, 'rb').read()
    src = out / '.src'
    src.mkdir(parents=True, exist_ok=True)
    for d in ('music', 'fallback/controls', 'scenes'):
        (out / d).mkdir(parents=True, exist_ok=True)

    sfx_ctl = lz_decode(rom[slice(*SFX_CTL)], 13)
    (src / 'music.ctl').write_bytes(lz_decode(rom[slice(*MUSIC_CTL)], 13))
    (src / 'music.tbl').write_bytes(rom[slice(*MUSIC_TBL)])
    (src / 'sfx.ctl').write_bytes(sfx_ctl)
    (src / 'sfx.tbl').write_bytes(rom[slice(*SFX_TBL)])
    ent = tables(rom)[0]
    songs = []
    for i in range(len(ent) - 1):
        a, b = resolve(rom, ent, i)
        songs.append(inflate(rom[a:b]) if b > a else b'')
    head = 4 + 8 * len(songs)
    body, rows = b'', b''
    for s in songs:
        rows += struct.pack('>II', head + len(body) if s else 0, len(s))
        body += s + b'\0' * (-len(s) % 8)
    (src / 'songs.s1').write_bytes(b'S1' + struct.pack('>H', len(songs)) + rows + body)

    sounds = sound_count(sfx_ctl)
    core, scenes = read_map(map_path)
    if any(not 1 <= n <= sounds for ids in [core, *scenes.values()] for n in ids):
        raise ValueError(f'{map_path}: a sound outside 1..{sounds}')

    workers = os.cpu_count() or 4
    with ThreadPoolExecutor(max_workers=workers) as pool:
        song_ids = [i for i in range(1, len(songs)) if songs[i]]
        songs_made = dict(zip(song_ids, pool.map(convert_song, [(author, src, out, i) for i in song_ids])))
        sound_sizes = list(pool.map(convert_sound, [(author, src, out, n) for n in range(1, sounds + 1)]))

    core_bytes = write_pack(merger, out, 'core', core) if core else 0
    scene_bytes = [0] * MAP_COUNT
    for m, ids in sorted(scenes.items()):
        if ids:
            scene_bytes[m] = write_pack(merger, out, f'scenes/{m}', ids)

    flat, first, count = [], [], []
    for m in range(MAP_COUNT):
        ids = scenes.get(m, [])
        first.append(len(flat))
        flat += ids
        count.append(len(ids))
    timing = [song_timing(s) for s in songs]
    song_bytes = [songs_made[i][0] if i in songs_made else 0 for i in range(len(songs))]
    song_loops = [int(songs_made[i][1]) if i in songs_made else 0 for i in range(len(songs))]
    text = ('/* Made by tools/dc_aicaflow.py from the ROM and dreamcast/dk64.afsfx. */\n'
            '#ifndef DK64_AICAFLOW_MANIFEST_H\n#define DK64_AICAFLOW_MANIFEST_H\n'
            f'#define DK64_AFX_SOUND_COUNT {sounds}u\n'
            f'#define DK64_AFX_SONG_COUNT {len(songs)}u\n'
            f'#define DK64_AFX_MAP_COUNT {MAP_COUNT}u\n'
            f'#define DK64_AFX_CORE_COUNT {len(core)}u\n'
            f'#define DK64_AFX_CORE_BYTES {core_bytes}u\n'
            + c_array('unsigned short', 'dk64_afx_core_ids', core)
            + c_array('unsigned short', 'dk64_afx_scene_ids', flat)
            + c_array('unsigned short', 'dk64_afx_scene_first', first)
            + c_array('unsigned short', 'dk64_afx_scene_count', count)
            + c_array('unsigned int', 'dk64_afx_scene_bytes', scene_bytes)
            + c_array('unsigned int', 'dk64_afx_song_bytes', song_bytes)
            + c_array('unsigned int', 'dk64_afx_song_tempo', [x[0] for x in timing])
            + c_array('unsigned short', 'dk64_afx_song_division', [x[1] for x in timing])
            + c_array('unsigned char', 'dk64_afx_song_loops', song_loops)
            + '#endif\n')
    header.parent.mkdir(parents=True, exist_ok=True)
    if not header.exists() or header.read_text() != text:
        header.write_text(text)
    (out / 'manifest.json').write_text(json.dumps({
        'core': core, 'core_bytes': core_bytes,
        'scenes': {str(m): ids for m, ids in sorted(scenes.items())},
        'scene_bytes': {str(m): b for m, b in enumerate(scene_bytes) if b},
        'song_bytes': {str(i): b for i, b in enumerate(song_bytes) if b},
        'sound_bytes': {str(n + 1): b for n, b in enumerate(sound_sizes)},
        'rom_sha1': hashlib.sha1(rom).hexdigest()}, indent=1) + '\n')
    big = max(song_bytes)
    print(f'dc_aicaflow: {len(song_ids)} songs (largest {big} bytes in AICA RAM, song {song_bytes.index(big)}), '
          f'{sounds} sounds, core pack {len(core)} sounds {core_bytes} bytes, {len(scenes)} scene packs')


if __name__ == '__main__':
    main()
