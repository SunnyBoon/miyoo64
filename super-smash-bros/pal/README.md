# Super Smash Bros. PAL test build

Use a European NALP revision 0 cartridge dump. This one 32 MiB ROM contains English, French and German. The SHA-1 in big-endian byte order is 6ee8a41fef66280ce3e3f0984d00b96079442fb9. The US build remains the default.

## Build and install

Run in super-smash-bros with a clean checkout, Docker, the Miyoo toolchain image, Python 3, GNU binutils, a host C compiler and Make.

```sh
export IMAGE=conker-m53-arm JOBS=2
bash pal/release.sh /path/to/NALP.z64 /path/to/new-output
```

The build selects PAL=1 in port/build/miyoo-pal. The release script checks the ROM, source provenance, save-state ranges and package inputs, then scans the executable and all other payloads against the cartridge and 2,149 decoded files. It retains the upstream allowance for matches in compiled decomp tables. Only the executable, icon, launcher and Onion configuration go into SmashPAL.zip.

Extract at the card root. Put a verified, uncompressed dump in App/SmashPAL or Roms/N64. The first launch builds data/romdata.bin. Allow space for that cache and saves. Use Up/Down and A at startup. The launcher remembers the most recent language in data/language. The Miyoo menu follows that choice. One cartridge means shared SRAM and states across languages. Back up data before upgrades. Save states require the matching build.

## Implementation and limits

The existing C port provides the game logic. The PAL reader uses the physical cartridge order for scanning. The loader maps logical file IDs and dependencies, including a separate tutorial caption file. PAL-specific offsets cover sprites, models, camera tracks and palettes. The localized menu captions are shown below English controls. The original US menu did not implement the European language option, so a panel before gameplay supplies the choice. The sound bridge selects regional triplets at the public effect entry points.

Normal playback budgets five displayed frames for six US simulation ticks. The aim is 50 pictures per second with real-time timers. This preserves the port's US simulation and is an approximation of PAL timing. PAL balance changes, input latency, complete localization and the full set of sound events still need reference comparisons. No support for transferring US states is implied.

## Manual checks

Check all three language choices, their persistence, the menu captions and How to Play. Play 1P from character selection through a result screen. Test VS with CPU opponents, stage selection, items, camera and platforms. Listen for character and stage announcements, effects and timing. Test SRAM persistence across a cold launch, state save/load, the physical power button, resume and return to Onion.
