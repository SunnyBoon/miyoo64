"""Reproduce the pinned compressor's PAL overlay order for the private leak scan."""
import hashlib
from pathlib import Path
import sys
import zlib

rom = Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest() != 'bb359a75941df74bf7290212c89fbc6e2c5601fe':
    sys.exit('Expected Banjo-Kazooie Europe NBKP revision 0 in .z64 order')
# Segment starts and compressed code lengths from bk_rom_compressor's PAL layout.
pairs = [(0xf3d980,0x1c95c), (0xf5bec0,0x64e3d), (0xfc8460,0x1db1), (0xfca3c0,0x2d9a),
         (0xfcd5c0,0x5121), (0xfd2cc0,0x3291), (0xfd6900,0x1e33), (0xfd8930,0x5139),
         (0xfdde80,0x4bd6), (0xfe3060,0x5414), (0xfe8ca0,0x2538), (0xfeb540,0x1bdd),
         (0xfed780,0x6557), (0xff4a50,0x56ad), (0xffa830,0x414e), (0xfff090,0xe)]
out = bytearray(rom[:pairs[0][0]])
pairs[3], pairs[4] = pairs[4], pairs[3]
for base, length in pairs:
    for off in (base, base+length):
        if rom[off:off+2] != b'\x11\x72':
            sys.exit(f'Invalid segment at {off:x}')
        out.extend(zlib.decompress(rom[off+6:], -15))
if hashlib.sha1(out).hexdigest() != 'e93112b7a5da3788a8c6f99ac7f45f8a068a6df5':
    sys.exit('Decompressed image does not match decompressed.pal.yaml')
Path(sys.argv[2]).write_bytes(out)
