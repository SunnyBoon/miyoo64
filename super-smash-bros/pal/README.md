# Super Smash Bros. PAL

Use a European NALP revision 0 cartridge dump. This one 32 MiB ROM contains English, French and German. The SHA-1 in big-endian byte order is 6ee8a41fef66280ce3e3f0984d00b96079442fb9. The US build remains the default.

## Build and install

Run in super-smash-bros with a clean checkout, Docker, the Miyoo toolchain image, Python 3, GNU binutils, a host C compiler and Make.

```sh
export IMAGE=conker-m53-arm JOBS=2
bash pal/release.sh /path/to/NALP.z64 /path/to/new-output
```

The build selects PAL=1 in port/build/miyoo-pal. The release script checks the ROM, source provenance, save-state ranges and package inputs, then scans the executable and all other payloads against the cartridge and 2,149 decoded files. It retains the upstream allowance for matches in compiled decomp tables. Only the executable, icon, launcher and Onion configuration go into SmashPAL.zip.

If `App/SmashPAL` already exists, back up the entire folder, including `data`, and move it outside `App` before extracting. Keep the old saves, save states and cache separate. There is no automatic migration.

Extract `SmashPAL.zip` at the SD card root. Put a verified, uncompressed dump in `App/SmashPAL` or `Roms/N64` and launch **Super Smash Bros. PAL** from Onion. The first launch builds data/romdata.bin. Allow space for that cache and saves. Use Up/Down and A at startup. The launcher remembers the most recent language in data/language. The Miyoo menu follows that choice. One cartridge means shared SRAM and states across languages. Back up data before upgrades. Save states require the matching build.

## Implementation and limits

The existing C port provides the game logic. The PAL reader uses the physical cartridge order for scanning. The loader maps logical file IDs and dependencies, including a separate tutorial caption file. PAL-specific offsets cover sprites, models, camera tracks and palettes. The localized menu captions are shown below English controls. The original US menu did not implement the European language option, so a panel before gameplay supplies the choice. The sound bridge selects regional triplets at the public effect entry points.

### NALP revision 0 gameplay

The native C implementation uses the existing port's common routines. The following offsets are byte offsets in a big-endian European dump.

* At `0x38cc` the cartridge arms an interval timer for 781,218 Count cycles. At a nominal 46.875 MHz this gives about 60.0025 input and gameplay ticks per second. The timer drives taskman and controller messages. The 50 Hz field event services audio and framebuffer changes. The port carries the field phase and fractional microseconds in the save-state region. It presents the last submission before the next field, subject to the existing overload policy. Hardware interrupt latency and display timing remain approximations.
* The timer at `0x90458` and minute conversion at `0x90704` use 3,600 ticks per minute. On GO and unpause, `0x91c1c` and `0x91a2c` count the first update immediately by setting the scheduler count to one and the timer stamp to zero. At `0x20bc8` the PAL audio path selects 50 fields per second. At 32 kHz the target is 640 samples per field on average. The native mixer uses multiples of 184 samples and adjusts to the device queue.
* The loader already supplies European fighter data and motion events, including Link and Samus air speed, Link's weight multiplier and the modified attack scripts. Apply the extra code constants for Link's aerial Spin Attack (72 upwards, 0.4 drift after the attack and 0.78 landing animation rate) and Samus's Screw Attack (17 horizontal limit). See `0xe0918`, `0xe0588`, `0x1090a8`, `0xda2f8`, `0xda47c` and `0xda4d4`.
* Sound numbers in fighter attributes and cartridge motion scripts are already regional. Convert them to the engine enumeration once before the existing language mapping. Compiled scripts use engine numbers directly.

This is a targeted PAL adaptation of the US decompilation. There is no matching PAL build of the entire game here. Fighter traces cover selected actions. CPU decisions, all stage and item behavior, scoring, physical input and audio timing still require broader reference tests. Some text remains English. Save states from the original PAL build are incompatible with this build.

## Manual checks

Check all three language choices, their persistence, the menu captions and How to Play. Play 1P from character selection through a result screen. Test VS with CPU opponents, stage selection, items, camera and platforms. Listen for character and stage announcements, effects and timing. Test SRAM persistence across a cold launch, state save/load, the physical power button, resume and return to Onion.
