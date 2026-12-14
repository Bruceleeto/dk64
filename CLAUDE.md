# DK64 decomp → native port

> **Branches.** The Linux port (`Makefile.pc`, `linux/gfx/`, the SDL/GL renderer and the `pc_texwalk`
> texture/model packs) last works on **`main`** and **`dreamcast`**. On **`dreamcast2`** it is removed:
> the Dreamcast build there draws with DKR's renderer (`dreamcast/gfx.c`, copied from
> `../Diddy-Kong-Racing/dreamcast`) fed by `dreamcast/dl.c`, a display-list walker. The Linux sections
> below describe `main`/`dreamcast`. For Linux, or for comparing against Linux, check out one of those.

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
  build_rom.py), the overlay RAM bounds in `globalInit`, and the
  `0x805FB300` literal in boot (`TODO-shift`). global_asm can grow by only
  ~0xF00 bytes before reaching the 8 MB ceiling at 0x80800000.

### Names and where things are

global_asm functions carry `../decomp_dk64`'s names (`symbol_addrs.us.txt`, which splat names the asm from);
the ~110 it doesn't name, or that clash with libultra's, keep `func_global_asm_X`. The maths (what SH4ZAM would
replace) is in `src/global_asm/math/`: vec3f, matrix (`guMtx`-style, look-at), matrix_rotation,
bone_matrices (`actorBuildBoneMatrices`, asm + `.hasm.c`), fixed_point_trig, inverse_trig, asin_fixed,
sincos, sin_approx, float_convert, float_ceil, random. On the ports the per-vertex maths is the renderer's
(`linux/gfx/gfx.c`, `dreamcast/gfx_pvr.c`). Renaming a file means its splat entries (`decompressed.us.yaml`,
its `.rodata`/`.data` lines too) and the `GLOBAL_ASM` paths; a named function needs a `symbol_addrs` line.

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

## Status (2026-12-10)

- **Phase 1 is done:** every function has C (`tools/port_progress.py`: 0 left).
  The matching build still byte-matches baserom.
- **Handwritten asm still to rewrite:** 38 files, ~34 KB (`port_progress.py -v`).
  Most is libultra/boot asm (`entry.s`, `exceptasm`, `bcopy`, cache/TLB/COP0
  helpers), which the native ports replace. The game files are
  `code_124780.s`, `math/bone_matrices.s`, `code_77B90.s`, `math/asin_fixed.s`, `code_61690.s`,
  `math/sincos.s`, `math/sin_approx.s`, `code_15010.s` and the hasm `8060EE60`/`8065C990`. gcc builds use C
  for game hasm (`X.hasm.c`, or C under `#ifndef __GNUC__`).
- **Linux port (phase 3) boots and plays:** rendering, textures, audio and input
  all work. It hasn't been tested much beyond the first few areas; see below.

## Linux port (`Makefile.pc`, `linux/`, `port/`)

```sh
make -f Makefile.pc -j$(nproc)          # ./dk64: 32-bit, no-PIE, text at 0x40000000
./dk64 [--headless] [--seconds N] [--map M]   # reads build/assets.bin (./dk64 baserom.us.z64: the ROM)
SDL_VIDEODRIVER=offscreen ./dk64 ...     # GL without a window
gdb -q -batch -ex run -ex bt --args ./dk64   # core dumps are off; catch crashes this way
make -f Makefile.pc clean
```

Guard game-code changes with `#ifdef TARGET_PC`, and re-verify the matching ROM before
committing. ROM-derived data goes in `build/` only. The user play-tests: launch it
windowed under gdb and let them look rather than running long tests.

- **Pieces:** `linux/reimpl.c` (OS: threads as ucontexts, timers, SP/AI, PI),
  `linux/main.c` (VI loop), `linux/gfx/` (webby-kong's F3DEX2 HLE renderer,
  `../webby-kong`, CC0), `linux/audio/` (webby's naudio HLE + SDL output),
  `linux/input.c`, `port/endian/` (asset swappers from webby). SDL headers clash
  with `os_libc.h`: keep SDL code in files that include no N64 headers.
- **Memory:** host pointers (>= 0x10000000); segmented addresses are below that.
  Game memory is one 16 MB block from 0x40000000 to `_end`. The game adds
  0x80000000 (KSEG0) to some addresses, and the N64 masks RDRAM addresses to 24 bits
  (audio commands): `gfxHost` and naudio's `ramAddr` undo both.
- **Endianness found so far:** libultra's `du` hi/lo words (`sinf`/`cosf`
  tables); struct-typed data with nested unions (`tools/pc_data.py`); big-endian
  data read from ROM: segment 1 (`code_450.c`), sound banks and sequence headers,
  the sequence offset table, collision cells streamed per area (`code_6AF80.c`).
  The renderer keeps framebuffers big-endian like RDRAM, so CPU writes to a
  framebuffer must store BE values and call `portGfxCpuWrote` (the clears in
  `code_450.c` and `heap.c`; a wrong clear shows as a dark green border).
  The CPU framebuffer effects webby hooks in its patch 0008 are all ported (copy the
  frame back with `portGfxSyncRdram`, byte-swap pixels, report writes with
  `portGfxCpuWrote`). Depth read and clears are confirmed. These three have not been
  seen in game yet; check them when you get there:
  - **Sepia photo:** `ACTOR_PICTURE` (202) captures the view (`806FFF88` in
    `code_103AB0.c`, spawned via `actorPhotoUpdate`) and fades it to white
    (`807002AC`).
  - **Screen blur:** the pause menu's Mystery menu (`ACTOR_PAUSE_MENU_MYSTERY_MENU`,
    `806ACFFC` starts wipe type 7); the blur is imported `8062A3F0`.
  - **Screen wipes/transitions:** `screenWipeStart(type)` copies the frame
    (`8070A848` in `code_10E1D0.c`). Started by script command 0x11 (`code_2C910.c`)
    and a player state, `806DB3AC` in `code_D78D0.c` (types 6 and 2). The transition
    mask is `8070B05C`.
  Wrong byte order shows as noise or colour garbage. A missing copy-back shows a stale
  or blank image.
- **Layout (x86-32 vs N64):** `long long`/`double` are 4-aligned in x86-32 structs, 8 on
  the N64. `Mtx` is made 8-aligned under `TARGET_PC` (both `gbi.h` copies). Without that,
  the text glyph struct lost 4 bytes, the imported code read its `next` as NULL, and
  speech bubbles showed one letter per row. Other structs with 64-bit fields may
  still differ. `pc_data.py` types a struct array across the labels splat put inside
  it that no C names (`MapSongData`: the Aztec sound crash).
- **Bad display-list addresses:** a texture address like `0xb44` (seen once while
  warping Japes→Aztec) reads zeros from a stand-in for N64 low RDRAM (`gfx.c`).
- **Timing (fragile):**
  - `frame()` is the interrupt. Threads it wakes run only after it returns
    (`pc_interrupt_begin/end`). Switching mid-handler let a woken thread reuse
    the stack an `OSTimer` was on while `__osTimerInterrupt` still read it.
  - VIs are paced against an absolute 60 Hz deadline (`main.c`).
  - `osGetCount` runs on VI time: one VI per VI, plus wall time within one,
    capped at half a VI. Timers fire only at VIs. The scheduler re-arms a
    ~6 ms audio timer every other VI, and it must fire at the next VI. Re-armed
    while pending, it corrupts the timer list. Fired a VI late, the audio thread
    finds no task queued and waits forever (silence after the first sound).

- **Known bugs:**
  - Intro, turntable shot (map 0x4C): a watermelon shows between the decks that
    ares doesn't draw. The loaded actor types match ares exactly (28, same
    order), so a model piece of one of them should be hidden (scaled to zero,
    or a display-list branch skipped) or something is read with the wrong
    byte order. Next: skip drawing one actor type at a time to find which.
  - Aztec entrance (map 0x26), compared with ares: a green spinning object near
    the ceiling is missing, and the torch light on the near walls (warm in ares)
    is dark.
  - Factory (0x1A): 12 s after the warp, ares has moved on to map 0x1C, while
    the PC is still in the intro cutscene.
- **Comparing with ares:** to warp, patch the first 8 words of
  `timerQueueUpdate` (called every frame) for 2 frames with a stub
  that calls `mapRequestTransitionFast(map, 0)` (`writev32`,
  `setRecompiler(false)`), then restore them. `ares-test` drops the last part of
  a directory argument when saving (it writes to the parent directory).

## Dreamcast build (`Makefile.dc`, `dreamcast/`)

```sh
source /opt/toolchains/dc/kos/environ.sh
make -f Makefile.dc -j$(nproc)           # ./dk64.elf; DC_ROM_MOUNT=/cd reads from disc
./testcast dk64.elf                      # run it (flycast that acts like a Dreamcast)
SDL_AUDIODRIVER=dummy ./testcast dk64.elf   # silent, for test runs
```

Same code as the Linux port: only the renderer, audio output and input differ
(`dreamcast/null.c` for now). A bug on the Dreamcast should reproduce on Linux.
`testcast` serves the `pc/` folder beside the ELF as `/pc` (dcload), so the game
reads `/pc/assets.bin` (and `/pc/textures.bin`); `make -f Makefile.dc` puts them there
(`pc/` is git-ignored). Look for `dcload: /pc/ is ./pc` in its log. `-headless-seconds N`
runs without a window.

**Audio and frame pacing are tied.** The scheduler (`code_131B0.c`, `schedHandleRetrace`) arms the timer that sends
the audio thread its message 5 only while an audio task is queued, and its audio slot paces the frames. With no audio
task the audio thread stalls after one frame and the game runs at ~60 fps instead of 30. So under `DK64_AICAFLOW` the
audio thread still submits a task each frame, an empty one (`audioAfxTask`, `code_6710.c`).

**Linker GC drops functions only data names.** KallistiOS links with `-Wl,--gc-sections`, and a function that only a
pin in `pins_dc.ld` names (`ptr_806DDAB0 = playerStateLedgeHang`, the player state table) isn't a root, so it was
dropped and its pin came out 0. Grabbing a ledge then called address 0, the BIOS: a silent reboot, on hardware and in
Flycast. A `sed` line in `Makefile.dc` adds `EXTERN(...)` for every symbol a pin names. It's a workaround: the
cleaner fixes are `-Wl,--no-gc-sections` on the `dk64.elf` link, or `tools/pc_data.py` writing the `EXTERN`s. A
silent reboot is a jump to 0: check `sh-elf-nm dk64.elf` for pins at `00000000`.

**Profiler.** `dreamcast/profile.c` (from the `dreamcast` branch): both triggers + Y shows the overlay. Zones are
exclusive (`PROF_ENTER`/`PROF_LEAVE` in `profile.h`); each thread switch (`switch_to`, `linux/reimpl.c`) enters a zone
named after the thread. The list shows ms a frame, the worst frame and calls a frame.

**Texture re-uploads.** The game frees textures and loads them again, and each reload is decoded and uploaded again
(`portGfxFreed` drops it). Cranky's speech bubble was the worst case: its cloud is 8 HUD textures (0x52-0x59) shown 2
frames each, and the HUD cache (`texCacheUpdate`, `code_8F4B0.c`) freed each after 2 frames unused, so ~20 ms a frame
went to re-uploads (18 fps). The ports keep HUD textures 20 updates over 64 slots, and `gfx_create_texture` converts
only the real texels and doesn't twiddle (as OoT's and MK64's ports).

**Possible bug: DK Rap words lag the song on hardware.** The AICA plays music in real time, but the rap captions count
game frames (`func_critter_8002904C`, `src/critter/code_4840.c`: `D_critter_8002A1CE++` once a frame, no lag factor),
so they only keep time at a steady 30 fps. In a hardware log the rap scene (map 0x4C) ran 15-20% slow (120 VIs took
2.2-2.5 s of AICA ticks, ~1000 a second). Catching up dropped VIs in `linux/main.c` (1 s limit instead of 100 ms)
didn't help and stuttered. Fixes: make that scene hold 30 fps on hardware, or set the song's tempo from the game's
real speed. Not yet checked: whether ares holds exactly 30 fps there (`object_timer` +30 a second).

## Asset packs (both ports; like DKR's assets.bin)

The game doesn't read the ROM at runtime. Everything is made from `baserom.us.z64` at build
time and lives in `build/` or `pc/`:
- `build/assets.bin` (`Makefile.pc`; `Makefile.dc` copies it to `pc/`):
  - `tools/pc_pack.py` unpacks every file of the 32 pointer tables (ROM 0x101C50). It pads
    files to table 26's sizes, which is what the game allocates.
  - `tools/pc_packswap.c` (host, linked with `port/endian`) runs each file through the game's
    own swappers. It marks swapped files ready (top bit of the size); the 2 files a swapper
    rejects stay unmarked and are swapped at load time.
  - `pc_pack_file()` (`linux/reimpl.c`) serves `getPointerTableFile`, the boot image
    (`code_450.c`) and songs (`code_6710.c`); none of them inflates anything.
  - Raw ROM reads (audio past 0x188AF00, table directories, collision cells streamed from
    uncompressed tables, anti-tamper words) are served from raw ranges in the pack. A read
    outside them stops with its address: add the range in `pc_pack.py`.
- `pc/textures.bin` (Dreamcast only), built offline from the ROM (`make -f Makefile.pc build/textures.bin`):
  - `tools/pc_texwalk.c` runs the Linux renderer (`gfxRunListForTool`, draw-all mode: no clipping, culling,
    `G_CULLDL`, and both `G_BRANCH_Z` paths) over every map (table 1), object model (4) and actor (5), and
    emulates the texture loads of code-drawn sites (fonts, sprites, effects, water/env, menu, critters, ...)
    from `build/pc/overlays.bin` (`pc_pack.py --overlays`). It writes each unique texture under the
    renderer's cache key, plus `build/pc/texwalk.txt` (key, size, format, source file, model).
  - Things it must do as the game does, or keys won't match: run every cell list of a chunk layer (each ends
    with its own `G_ENDDL`); object texture animations (header 0x6C), ground sprites (0x28) and quads (0x70);
    CI textures under every TLUT mode (lists inherit it); `PC_TEXTURE_TAIL` zeros after texture files
    (`port/port.h`, also in `getPointerTableFile`), since some loads read past a file's end.
  - `tools/pc_textures.c` converts them exactly as `texUpload` in `gfx_pvr.c` does. On a miss the DC
    decodes as before. Rebuild the pack after changing `texUpload`, the decoder or the key (`tileLayout`).
  - Not packable: framebuffer copies and the scrolling 320x240 background (14:0x2D/0x2E,
    `gfxDrawRotatedTiledBackground`: pieces change every frame). Those are decoded at run time.
  - To check coverage, log keys in `gfx_gl.c` (the `t0` tile, as the DC looks up) over several maps and
    diff them against `texwalk.txt`. Remove the logging after.
- `build/models.bin` / `pc/models.bin` (both ports; the Dreamcast uses it by default, Linux with `--native`): converted
  display lists, made by the same `pc_texwalk` run (`tools/pc_natconv.c`, format in `linux/gfx/gfx_native.h`).
  - Each map list (table 1) and object model list (table 4, both lists of a kind-1 object) is run twice, from
    all-clear and all-set state. Kept: vertex loads, triangles, top-level `G_CULLDL`s and matrices (`G_MTX`/`G_POPMTX`,
    run live by the interpreter). Each run of state commands and texture loads becomes one state record: the bits both
    runs agree on, over a mask. Textures are named by key (`GfxTile.natKey`), so a replay loads no TMEM. Vertices are
    read live through the segments, so the game's chunk lighting still shows.
  - Objects: the game patches six render-mode commands in object lists into calls to segment 6
    (`renderReplaceSegment6Commands`), which `renderSetSegment6AndFog` points at the mode for the object's alpha. The
    converter applies the same patch, keeps those calls (`NAT_CALL`, run live), and leaves the render mode after them
    to the call. Objects with texture animations draw per-frame copies of their lists and aren't converted.
  - Actors (table 5, `convertActor` in `pc_texwalk.c`): segment 3 is the vertices, 4 the bone matrices (run live).
    Their optional sections (a `G_DL` no-push through segment 7-15, which `renderEmitSegmentNodes` points either just
    after it or at its marker, a `G_NOOP` with w1 = the segment) become `NAT_SECTION`/`NAT_MARK`. The converter runs
    such a list four times (both starting states, sections drawn and skipped) and keeps after a section only the state
    both ways agree on. A mirrored model (`gfxSwapGeometryModeCullBits`) or one an animation patches
    (`controllerSetCommand`) is dropped (`portNatForget`) and interpreted.
  - Live texture loads (`NAT_LIVE`): a texture through a segment outside the file (eyes, mouths, water) or a call to an
    actor's segment 5 (the highlight's tile size, `mapRenderPlayerView`) makes the state commands before the next draw
    run live from the loaded file, matrices and segment-6 calls included. In the tool, segments outside the file point
    at buffers that are all clear in one run and all set in the other, so the state after a live run leaves those
    textures to TMEM (`natKey` 0).
  - Strips (`NAT_STRIP`): each run of triangles becomes strips, the triangles in their order (corners maybe rotated;
    reordering for longer ones waits for the Dreamcast speed work: 2.0 vertices a triangle now, 1.9 reordered, as in
    DKR). The Dreamcast sends a strip whole (`stripDraw` in `gfx.c`, `gfxBackendDrawStrip` in `gfx_pvr.c`): each
    corner turned to screen space once, the PVR culling back faces (`PVR_CULLING_CW`), and a header identical to the
    last one sent to its list skipped. A strip with a corner behind the near plane, or crossing the scissor, is drawn
    as triangles. Linux (no `gGfxBackendStrips`) always replays them as triangles, so `--native-check` doesn't see the
    Dreamcast's strip path. The checks compare each triangle at its least rotation
    (`gfxCanonTris`), and the CPU cull sums the signed area in a fixed order, so an edge-on triangle culls the same
    whichever corner comes first.
  - Not converted (they stay interpreted): `G_MOVEWORD`/`G_MOVEMEM`, rectangles, `G_BRANCH_Z`, `G_MODIFYVTX`, other
    calls outside the file, a live run that crosses a sub-list, and a `G_CULLDL` inside a sub-list. The interpreter calls
    that list's sub-lists, and those are converted on their own.
  - Replay happens at `G_DL` (`natRunOrCheck` in `gfx.c`). `getPointerTableFile` registers each loaded file
    (`portNatFileLoaded`), `heapFreeToPool` unregisters it (`portNatForget`), so freed memory never matches. A list
    matches by its file offset, its first command and the segments it needs. A list whose first texture is still a raw
    id (the game never resolved it: objects without a slot) falls back to the interpreter, which draws what the game does.
  - Checks: the tool replays every list from both starting states and must draw exactly what the list did.
    `./dk64 --native-check` runs both at run time (restoring TMEM between them) and prints `converted list at file
    offset ... differs`. It needs rendering on: `--headless` draws nothing, so use `SDL_VIDEODRIVER=offscreen` without it.

## Using Donkey-Kong-64-Recompiled (`../Donkey-Kong-64-Recompiled`)

A behavioural reference. Its `patches/*.c` (hand-written C for 168 functions)
map the N64-hardware-dependent areas a port must handle: heap/expansion,
framebuffer reads, lightning, timing, matrices. `DK64Syms/dump.toml` has
authoritative function boundaries and sizes.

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
- **Reuse from DKR:** `dreamcast/` (asset pipeline, native renderer, AICAflow
  audio). The Linux layer is DKR's structure with webby-kong's renderer and audio.
- **Dreamcast:** DK64 needs the 8 MB Expansion Pak, which fits in the Dreamcast's
  16 MB RAM, but the 32 MB ROM doesn't, so assets must stream from disc. Expect to
  need a native render path from the start.
- **gcc vs IDO:** in DKR, switching to gcc exposed undefined behaviour that caused
  hangs and freezes. Expect the same here.
