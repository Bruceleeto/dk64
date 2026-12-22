# Donkey Kong 64: Dreamcast port

A Dreamcast port built from the Donkey Kong 64 decompilation. You need your own copy of the US ROM: the
build makes everything the port uses from it, and nothing from the ROM is in this repository.

## Credits

This port is built on the decompilation by the [dk64_decomp](https://gitlab.com/dk64_decomp/dk64) project. The
decompiled game code, the tools that split and rebuild the ROM, and the names and research behind them are
their work.

## What you need

- **Linux** (Ubuntu or similar) with `git`, `make`, `python3` (with `venv`), `clang`, and a 32-bit host
  gcc (`sudo apt install build-essential gcc-multilib clang python3-venv`).
- **MIPS binutils** for the decomp's split step: `sudo apt install binutils-mips-linux-gnu`.
- **KallistiOS** in `/opt/toolchains/dc` (the standard `dc-chain` install), with the `sh4zam` kos-port
  built and installed.
- **`mkdcdisc`** on your `PATH`, only to make a disc image.
- **The ROM:** Donkey Kong 64 (USA), big-endian (`.z64`), saved as `baserom.us.z64` in the repo root.
  `sha1sum baserom.us.z64` must print `cf806ff2603640a748fca5026ded28802f1f4a50`. A `.n64` dump is
  byte-swapped: convert it to `.z64` first.

## Building

```sh
git clone --recursive -b dreamcast2 <this repo> dk64
cd dk64
cp /path/to/your/rom.z64 baserom.us.z64

# 1. Split the ROM (once). The port builds from what this extracts.
python3 -m venv .venv
.venv/bin/pip install -r requirements.txt
source .venv/bin/activate
make -j$(nproc)

# 2. Build the Dreamcast port.
source /opt/toolchains/dc/kos/environ.sh
make -f Makefile.dc -j$(nproc)
```

Step 2 makes:
- `dk64.elf`: the game.
- `pc/assets.bin`: every game asset, unpacked and converted for the Dreamcast.
- `pc/aicaflow/`: the music and sound effects, converted for the Dreamcast's sound chip.

If you cloned without `--recursive`, run `git submodule update --init --recursive` first.

## Making a disc

```sh
make -f Makefile.dc cdi
```

This makes `dk64.cdi`, a self-booting disc image with the game and its files. Burn it to a CD-R, or load it in
an emulator or an optical drive emulator.

## Running without a disc

The game looks for its files on the disc (`/cd`) first, then in the `pc/` folder beside `dk64.elf` through dcload
(`/pc`). So you can run `dk64.elf` straight from your PC:
- **On a Dreamcast:** with dcload-ip or dcload-serial, run `dc-tool-ip -t <dreamcast ip> -x dk64.elf` from the
  repo root, so `pc/` is served.
- **In Flycast:** open `dk64.elf`. Flycast's built-in dcload serves the folder the ELF is in.

## Rebuilding

- After changing code: `make -f Makefile.dc -j$(nproc)` again.
- To start over: `make -f Makefile.dc clean`.
- The asset packs are only rebuilt when the ROM or the packing tools change.
