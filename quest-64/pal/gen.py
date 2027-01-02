"""Generate private per-cartridge code with Quest's existing analysis tools."""
from pathlib import Path
import hashlib
import re
import subprocess
import sys

here = Path(__file__).resolve().parent
region, source, output, recomp = sys.argv[1:]
out = Path(output).resolve()
image = Path(source).resolve()
rom = image.read_bytes()
key = 'NET' + region
digest = dict(re.findall(r'\{"(NET[DFP])", "[^"]+", "([0-9a-f]{40})"', (here/'profiles.h').read_text()))
if len(rom) != 0x1000000 or rom[59:64] != key.encode()+b'\0' or hashlib.sha1(rom).hexdigest() != digest[key]:
    raise SystemExit('Expected big-endian ' + key)
out.mkdir(parents=True)
(out/'rom.z64').symlink_to(image)
# The library moves as a unit. The game's own DMA routine is in an earlier section.
delta, dma = {'P': (0, 0), 'F': (-0x40, 0), 'D': (0x70, 0x80)}[region]
with (out/'hle.txt').open('w') as f:
    for line in (here/'hle.txt').read_text().splitlines():
        if line.startswith('#') or not line.strip():
            continue
        name, address = line.split()
        offset = dma if name == 'q64_dma' else delta
        print(name, f'{int(address, 16)+offset:08x}', file=f)
# Only these eight internal COP0/TLB routines are unreachable behind the HLE.
# Fail on any new translation error instead of silently stubbing more functions.
stubs = (0x8003CB00, 0x8003D274, 0x8003D400, 0x8003EE50,
         0x80048020, 0x8004A3B0, 0x8004B268, 0x8004B870)
(out/'stubs.txt').write_text(''.join(f'func_{a+delta:08X}\n' for a in stubs))
subprocess.run([sys.executable, '-B', here.parent/'tools/q64recomp/gen_syms.py',
                out/'rom.z64', out, out/'hle.txt', out/'stubs.txt'], check=True)
symbols = (out/'q64.syms.toml').read_text()
if symbols.count('name = "hle_') != 50 or symbols.count('name = "stub_') != 8:
    raise SystemExit('Unexpected HLE or stub set for '+key)
if len((out/'overlays.txt').read_text().splitlines()) != 3:
    raise SystemExit('Missing overlays for '+key)
(out/'funcs').mkdir()
with (out/'recomp.log').open('w') as log:
    subprocess.run([recomp, 'q64.recomp.toml'], cwd=out, check=True,
                   stdout=log, stderr=subprocess.STDOUT)
