Paper Mario PAL native image converter, adapted from SunnyBoon/universal-guide-miyoo64,
`tools/converters/paper-mario-pal/guide_pal_rom_native.c` (source SHA-256
`3fb975292ad67989d943b2c92e73a52ebc7f70d408a2c6a19bf1cefab7d5022b`).
The upstream G3.12 source and device-tested binary provenance are documented in
that repository. The accompanying LICENSE.miyoo64 preserves the supplied licence;
rights and text provenance still require review before publication.

This port uses an app-local output directory, the pinned recipe and the PAL
port's normalized z64, v64, n64 and 48 MiB mirror handling. It contains no ROM
or generated images. The ROM and recipe are verified before image creation.
