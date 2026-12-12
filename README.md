# donkey

## Building

Put `baserom.us.z64` in the root and `source .venv/bin/activate`, then for N64:

```sh
make -j8                    # IDO, matches the original ROM
make -j8 NON_MATCHING=1     # IDO, all C
make -j8 COMPILER=gcc       # gcc, all C
```

Output: `build/us/donkeykong64.us.z64`.

### Linux and Dreamcast ports

Run `make` (above) once first: it extracts `asm/data/` from the ROM, which the ports build from.
The ports never read the ROM at run time. Their asset packs are made from `baserom.us.z64`
at build time (into `build/` and `pc/`, both git-ignored), so nothing has to be made by hand.

```sh
# Linux (32-bit, SDL2 + OpenGL): ./dk64, plus build/assets.bin
make -f Makefile.pc -j8
./dk64                      # --map 0x07 starts in a level, --headless --seconds N for tests

# Dreamcast (KallistiOS): dk64.elf, plus pc/assets.bin and pc/textures.bin
source /opt/toolchains/dc/kos/environ.sh
make -f Makefile.dc -j8     # also runs Makefile.pc for the packs
./testcast dk64.elf         # flycast with dcload serving pc/ as /pc
```

Linux needs a 32-bit host gcc (`gcc-multilib`) and the 32-bit SDL2 and OpenGL dev packages
(Ubuntu: `sudo dpkg --add-architecture i386`, then `libsdl2-dev:i386 libgl-dev:i386`). The Dreamcast
build needs a KallistiOS toolchain in `/opt/toolchains/dc`. Its texture pack (`textures.bin`) is
pre-converted offline by walking every map, model and actor through the renderer
(`tools/pc_texwalk.c`, `tools/pc_textures.c`).

Code layout notes (names, where the maths lives in `src/global_asm/math/`) are in `CLAUDE.md`.

<img src="./progress/progress_total.svg">

## Port progress (2026-12-10)

| | |
|---|---|
| Functions with C (`make NON_MATCHING=1`, `tools/port_progress.py`) | **100%** of every overlay |
| Byte-matching C (official count, badges below) | 71.19% of bytes, 92.34% of functions |
| Handwritten asm still to rewrite in C | 38 files, ~34 KB (`tools/port_progress.py -v`) |

The matching build is identical to the original ROM; the NON_MATCHING build (all C)
and a shifted build (`NMPAD=1`) boot to the main menu.

| Progress | .data | .rodata |
| -------- | ----- | ------- |
| <img src="./progress/progress_dk64_boot.svg"> | <img src="./progress/data_percent_dk64_boot.svg"> | <img src="./progress/rodata_percent_dk64_boot.svg"> |
| <img src="./progress/progress_global_asm.svg"> | <img src="./progress/data_percent_global_asm.svg"> | <img src="./progress/rodata_percent_global_asm.svg"> |
| <img src="./progress/progress_arcade.svg"> | <img src="./progress/data_percent_arcade.svg"> | <img src="./progress/rodata_percent_arcade.svg"> |
| <img src="./progress/progress_jetpac.svg"> | <img src="./progress/data_percent_jetpac.svg"> | <img src="./progress/rodata_percent_jetpac.svg"> |
| <img src="./progress/progress_bonus.svg"> | <img src="./progress/data_percent_bonus.svg"> | <img src="./progress/rodata_percent_bonus.svg"> |
| <img src="./progress/progress_boss.svg"> | <img src="./progress/data_percent_boss.svg"> | <img src="./progress/rodata_percent_boss.svg"> |
| <img src="./progress/progress_menu.svg"> | <img src="./progress/data_percent_menu.svg"> | <img src="./progress/rodata_percent_menu.svg"> |
| <img src="./progress/progress_minecart.svg"> | <img src="./progress/data_percent_minecart.svg"> | <img src="./progress/rodata_percent_minecart.svg"> |
| <img src="./progress/progress_multiplayer.svg"> | <img src="./progress/data_percent_multiplayer.svg"> | <img src="./progress/rodata_percent_multiplayer.svg"> |
| <img src="./progress/progress_race.svg"> | <img src="./progress/data_percent_race.svg"> | <img src="./progress/rodata_percent_race.svg"> |
| <img src="./progress/progress_critter.svg"> | <img src="./progress/data_percent_critter.svg"> | <img src="./progress/rodata_percent_critter.svg"> |

## Setup

Grab tools

```sh
git submodule update --init --recursive
```

Drop in `US` as `baserom.us.z64` (sha1sum: `cf806ff2603640a748fca5026ded28802f1f4a50`)

To extract and build the ROM use one of the installation options listed below.

### Docker

A Dockerfile is provided that is based on Ubuntu can be used for development and building the ROM.

Build the Docker image:

```sh
docker build -t dk64 .
```

Then the ROM can be built with Docker using `make`

```sh
docker run --rm -v ${PWD}:/dk64 --user $UID:$GID dk64 make -j8
```

This command will start the docker container, build everything, then exit.

See the [Makefile](./Makefile) for a full list of options and supported arguments, e.g. `make clean`.

---

Other tools and scripts can be used with the Docker container as well.

For example, running a script from the tools folder:

```sh
docker run --rm -v ${PWD}:/dk64 --user $UID:$GID dk64 python tools/generate_decompressed_rom.py
```

### Ubuntu

Ubuntu 18.04 or higher.

```sh
sudo apt-get update && \
  sudo apt-get install -y \
    binutils-mips-linux-gnu \
    build-essential \
    gcc-mips-linux-gnu \
    less \
    libglib2.0 \
    python3 \
    python3-pip \
    unzip \
    wget \
    libssl-dev \
    vbindiff

sudo python3 -m pip install -r requirements.txt

# ROM can now be built with:
make -j
```

### Arch (pacman)

Requires AUR (yay is used here). Make sure to replace `gcc-bootstrap` with the main `gcc` when prompted. pacman doesn't have our pip packages, and pip is configured with the `externally-managed-environment` flag enabled, so we will be using uv to generate a venv for this project.

```sh
sudo pacman -S \
  base-devel \
  less \
  glib2 \
  python \
  python-pip \
  unzip \
  wget \
  openssl \
  vbindiff \
  uv && \
yay -S \
  mips64-linux-gnu-gcc-bootstrap \
  mips64-linux-gnu-gcc

# set up the venv (one time only)
uv venv && \
uv pip install -r requirements.txt

# make our python venv available in PATH for this terminal session
source .venv/bin/activate
# compile dk64 (pass through the correct path to gcc)
make -j CROSS="mips64-linux-gnu-"
```
