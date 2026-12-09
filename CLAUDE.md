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

### Things that are hard-coded and break when code moves or grows

- `D_1050`, `D_113F0`, `D_CBE70`, `romAssetBin`, ... (overlay and asset ROM
  offsets) are absolute numbers in `undefined_syms_auto.us.txt`, not linker
  values. Assets never move, so only the overlay ones matter (handled above).
- Overlay RAM bounds in `gOverlayTable` (start, BSS start, end) are set by
  `func_global_asm_805FB300` (unmatched) from constants.
- global_asm runs 0x805FB300-0x807FF100 and the boot loader clears up to
  0x80800000: global_asm can grow by only ~0xF00 bytes before hitting the 8 MB
  ceiling.
- `0x805FB300` appears as a literal in the boot code (`TODO-shift`).

### Progress

`make NON_MATCHING=1` prints `tools/port_progress.py`: a function counts as done
once it has C, matching or not (official `make` progress only counts matches).
`tools/port_progress.py -v` lists what's left.

## What's left (as of 2026-12-09, 71.19%)

- **Unmatched C functions:** 345 functions (`#pragma GLOBAL_ASM`), ~496 KB.
  The per-function list is in `progress/progress.*.csv` (`matching=no`).
  - global_asm: 288 functions / 410 KB
  - boss: 5 / 29 KB
  - race: 17 / 18 KB
  - menu: 15 / 17 KB
  - bonus: 6 / 10 KB
  - minecart: 2 / 6 KB
  - boot, jetpac, critter, multiplayer: about 6 KB together
  - By size: 1 over 10 KB, 20 at 4–10 KB, 149 at 1–4 KB, the rest smaller.
- **Handwritten asm (hasm)** that needs C rewrites for phase 2:
  - `src/global_asm/code_{15010,16B60,17490,17A10,1E2D0,61690,77B90,124780}.s`
    (`124780` is mostly sprite data embedded in `.text`)
  - `src/entry.s`, `src/dk64_boot/{bcopy,interrupt,probetlb}.s`
  - libultra hasm segments in `decompressed.us.yaml`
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

## Plan for the remaining 30% (phase 1)

1. Import the 24 recomp-patch functions.
2. m2c the rest with `tools/m2ctx.py` context, fix until IDO compiles, mark NON_MATCHING.
3. Verify each function, since there's no byte comparison any more. Plan: a
   Unicorn-based MIPS harness that runs the original asm and the new build on
   identical captured inputs (registers + memory from ares) and compares memory
   writes, return values and calls.
4. Check early whether the build tolerates shifting (compressed overlays, ROM
   offsets). If it doesn't, put rewritten functions in a separate section and
   jump to them from the original location so the layout stays fixed.
5. Whole-game smoke tests in ares (`ares build/us/donkeykong64.us.z64`)
   after every batch of rewritten functions; later with recorded inputs.

## Port notes (phases 3–4)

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
