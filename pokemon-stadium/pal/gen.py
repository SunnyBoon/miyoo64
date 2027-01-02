"""Generate one private Stadium PAL translation using the tracked US analyzer."""
from pathlib import Path
import hashlib, subprocess, sys

base = Path(__file__).resolve().parent
tools = base.parent / 'tools/pksrecomp'
region, path, output, binary = sys.argv[1:]
rom = Path(path).resolve()
out = Path(output).resolve()
digest = hashlib.sha1(rom.read_bytes()).hexdigest()
if region not in ('D','F','I','S') or f'"NPO{region}"' not in (base / 'profiles.h').read_text() or not any(
    f'"NPO{region}"' in line and f'"{digest}"' in line for line in (base / 'profiles.h').read_text().splitlines()):
    sys.exit('Expected a verified NPO'+region+' cartridge in .z64 byte order')

# All four releases have the same PAL main layout up to the localized text routines.
# The German code after those routines is 0x120 bytes shorter.
shorter = 0x120 if region == 'D' else 0
lib = 0x7a0 - shorter
audio = (0x10 if region == 'I' else 0) - shorter
def translate(a):
    if 0x80055bb0 <= a < 0x80070000:
        return a + lib
    if a in (0x800020b0, 0x8000218c, 0x80001c90):
        return a - 0x30
    if a in (0x80048590,0x80048684,0x80048904):
        return a + 0x85b0 + audio
    if a in (0x86c043c4,0x86c04480):
        return a + 0x50
    if a in (0x8003cadc,0x8003cb28):
        return (0x80042c5c if a == 0x8003cadc else 0x80042cb4) + audio
    return a

out.mkdir(parents=True,exist_ok=True)
work = out / 'analysis'
work.mkdir(exist_ok=True)
for name in ('analyze.py','mips.py','gen_syms.py','fragments.py','spcheck.py','run_recomp.sh'):
    if not (work/name).exists():
        (work/name).symlink_to(tools/name)
if not (out/'rom.z64').exists():
    (out/'rom.z64').symlink_to(rom)
assert (out/'rom.z64').samefile(rom)
with (work/'hle.txt').open('w') as f:
    for line in (tools/'pks_us_hle.txt').read_text().splitlines():
        bits = line.split('#')[0].split()
        if not bits or 'hh_pks_bank_wait' in bits:
            continue
        n = 2 if bits[0]=='hook' else 1
        print(*bits[:n], *(f'{translate(int(x,16)):08X}' for x in bits[n:]), file=f)
with (work/'known_stubs.txt').open('w') as f:
    for line in (tools/'known_stubs.txt').read_text().splitlines():
        print('func_%08X' % translate(int(line[5:],16)),file=f)
subprocess.run(['bash',work/'run_recomp.sh',rom,out,work/'hle.txt',binary],check=True)
