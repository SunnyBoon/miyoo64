# Pokémon Stadium Universal PAL for Miyoo Mini Plus

This optional build uses the first European Pokémon Stadium. Use an uncompressed cartridge dump in the app folder or Roms/N64. The selector checks the complete normalized SHA-1, header, size and revision. A single valid dump boots directly. With several, use Up/Down and A or Start. B returns to Onion.

| Cartridge | Language | SHA-1 of the 32 MiB .z64 file, revision 0 |
| --- | --- | --- |
| NPOD | German | 6a25903e733f071e7d6ea54529b7fd60b760cda3 |
| NPOF | French | 4f7267ccaba4a8a9b0ae2cb89e191bc69b153ddc |
| NPOI | Italian | db5f2797c377fa8957b97465fc5738d6999ff240 |
| NPOS | Spanish | f39911ad0bedccc3e44d4338507c73bfa97856bf |

The English release is outside this build. The separate US app is unchanged. Use rental teams. The upstream implementation does not emulate a Transfer Pak or GB Tower.

## Building locally

Run from pokemon-stadium with Bash, Python 3, NumPy, pyelftools, patch, Docker and the Miyoo toolchain image. Supply a clean, built N64Recomp checkout at ffb39cdad1da5de07eaaa48bd1db4a89a7986771. Use four verified local big-endian dumps named NPOD.z64, NPOF.z64, NPOI.z64 and NPOS.z64. Symlinks work. Keep both new private work directories outside Git.

```sh
export N64RECOMP=/path/to/N64Recomp
export ROM_DIR=/path/to/dumps
export IMAGE=conker-m53-arm JOBS=3
bash pal/build.sh /path/to/first
bash pal/build.sh /path/to/second
python3 pal/package.py /path/to/first /path/to/second /path/to/new-output
```

The build patches a private copy of hh, derives symbol and hook addresses per ROM and runs the tracked recompiler workflow. PAL retraces run at 50 Hz. The audio clock and interpolation interval follow that timing. The four programs share a runtime implementation and rasterizer. The launcher binds the selected file to an executable which verifies it again. Each cartridge has its own state magic, build stamp, FlashRAM and data directory. Never distribute generated sources, private build trees, ROMs, saves or captures.

## Installation and testing

Extract PokemonStadiumPAL.zip at the card root. Leave its App/PokemonStadiumPAL folder separate from any existing installation. Keep player files under data/NPOx. The most recent cartridge ID is stored in data/last. Back up saves before replacing a test version. States are tied to the exact build.

Start with one ROM, then add a second and check the remembered selection. Play a rental cup through a complete match and verify the language, effects and timing. Save a state, reopen it after a cold launch, switch language and confirm slot isolation. Check the game menu, sound on the speaker, sleep, wake, power-off resume and return to MainUI. Repeat on the other cartridges. Test the Kids Club separately.
