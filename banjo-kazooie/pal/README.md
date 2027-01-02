# Banjo-Kazooie PAL for Onion

Use the single European NBKP revision 0 cartridge, 16 MiB. Its SHA-1 in .z64 order is `bb359a75941df74bf7290212c89fbc6e2c5601fe`. It includes English, French and German. The same ARM executable reads all three language tables.

## Install

Extract `BanjoKazooiePAL.zip` at the SD root. Put your own uncompressed European dump in `App/BanjoKazooiePAL/rom.z64`. The usual card search also accepts .z64, .v64 and .n64 in Roms/N64. A dump found elsewhere is normalized into the app's data folder. Keep your own files and back up your EEPROM before updating.

Choose a language with Up/Down and A or START. B returns to Onion. The app remembers the selection in `data/language`. All three languages share the cartridge's EEPROM. To switch language, start a new session instead of loading an existing state. The Miyoo start prompt follows the selector. Once the game starts, all Miyoo menus follow the active dialogue language, including after a state load. A confirmed in-game choice updates the next launch default. Loading a state leaves that preference alone. See [the controls](../README.md#controls). Use the in-game save and quit option before updating. Save states depend on the build.

## Build from banjo-kazooie/

Use the existing Miyoo toolchain image, Bash, git, patch and Python 3 with numpy. The image must provide `/opt/miyoomini-toolchain`. The pinned decompilation is cloned from GitLab. Set BK_SOURCE to an existing local clone to reuse its Git objects. Keep the two build trees and game data private and outside the checkout.

```sh
export IMAGE=conker-m53-arm
pal/build.sh /private/bk-a /private/NBKP.z64
pal/build.sh /private/bk-b /private/NBKP.z64
python3 -B pal/package.py /private/bk-a /private/bk-b /private/bk-release
```

The build applies the existing handheld patch, then PAL-only source and runtime changes in a private tree. It selects VERSION_PAL, maps the PAL heap and sound banks, updates map models, demo input, dialog and quiz references, and sets 50 Hz VI and PAL audio timing. The selector uses the 32-bit handoff from [the reviewed Snap PAL selector](https://github.com/mr-finster/miyoo64/pull/95). The game loads its assets from the player's ROM. The package excludes the ROM and extracted data.

The private scan reconstructs the PAL overlay layout and verifies the decompressed image against the pinned YAML digest. Packaging requires equal staged files and applies the upstream Banjo leak policy of 2,048 matching windows for the compiled executable and zero for other files. This is a bounded match check. Review the results before distribution.

## Acceptance checks

Start each language from a cold boot. Check the title, file selection, opening conversation and Spiral Mountain before testing other worlds. Verify accented text, music and speech, normal save and reload, a same-build state round trip, MENU, physical sleep and a full power cycle. A scripted warp can isolate a map from the normal route. It does not establish that the normal route is playable.
