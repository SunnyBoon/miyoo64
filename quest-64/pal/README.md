# Holy Magic Century PAL for Onion

One app runs three European releases of Quest 64. Use your own retail cartridge dump. The PAL build uses the existing Quest handheld layer with private build-time changes. The USA app, ROM search and saves remain separate.

| Release | Code | Game and system menu | Revision | SHA-1 after conversion to big endian |
| --- | --- | --- | --- | --- |
| Europe | NETP | English | 0 | `139607eba03326fbe9d899663c56e64042d51e84` |
| France | NETF | French | 0 | `610bf1f4a5cbeb2d6dc3ae1dafc5b3b818f69c26` |
| Germany | NETD | German | 0 | `ac5457fff3fcc8d6acffb60fa9a99846d36facf8` |

## Install

Extract `HolyMagicCenturyPAL.zip` at the SD root. Put one or more unpacked 16 MiB dumps in `App/HolyMagicCenturyPAL/` or `Roms/N64/`. Use .z64, .v64 or .n64. The selector checks cartridge ID, revision, size and normalized SHA-1. Renaming a file cannot change its language. A single supported edition starts immediately. With multiple editions, use Up/Down, A or START to launch, B to cancel. The last confirmed cartridge is highlighted next time.

Keep your ROM on the card. The game reads the cartridge data at runtime. The app stores `data/last`, a launch log and separate `data/NETP/`, `data/NETF/` and `data/NETD/` directories. Each contains the game's own Controller Pak and any state files. No extracted asset cache is shared. Save normally at an inn before updating. States depend on the exact build and cartridge.

Use the [Quest controls](../README.md#controls). MENU opens the localized handheld menu. Save and load in the same edition. To check resume, return to that edition after shutdown. The selector uses a 32-bit 640×480 surface and clears both pages before launching the game. The standard runtime manages CPU boost and restores the governor on exit.

## Build from quest-64/

Use Bash, Python 3 with numpy and pyelftools, git, patch, Docker and the shared Miyoo toolchain image. Set IMAGE to an existing compatible local image with the toolchain at `/opt/miyoomini-toolchain`. Build N64RecompCLI from the clean [pinned checkout](../DECOMP_COMMIT) into `build/N64Recomp` first. All three big-endian inputs are required to build the complete app. Symlinks work. Use private directories outside the checkout.

```sh
export N64RECOMP=/absolute/path/to/N64Recomp
export ROM_DIR=/private/cartridges
export IMAGE=conker-m53-arm
pal/build.sh /private/hmc-a
pal/build.sh /private/hmc-b
python3 -B pal/package.py /private/hmc-a /private/hmc-b /private/hmc-release
```

The ROM directory contains three files named `P.z64`, `F.z64` and `D.z64`. Each build generates a separate symbol table and three overlays per image. The library and game DMA offsets differ. The region-specific state magic and deterministic build stamp prevent cross-loading. No generated C enters Git. The package check compares both builds, verifies the embedded targets and stripped files, rejects unexpected files and runs the Quest leak scan against each ROM with zero allowed matches. The scan can take several minutes.

## Acceptance checks

Run `./selector --list` from the app directory. Compare one-ROM and multiple-ROM startup. Check the first conversation, accented text, status screen, Controller Pak save at an inn, reload after a cold start, battle spells and field transitions in each edition. Verify MENU, quick save and resume, then check speaker output and real power-button sleep on the target device. A blank newly formatted Pak does not establish a successful inn save.

The selector, menu integration and release checks adapt the reviewed [Snap Universal PAL implementation](https://github.com/mr-finster/miyoo64/pull/95) at `744603a7`. All files needed at build time are included here or already present in main.
