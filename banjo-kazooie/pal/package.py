"""Package independently built Onion files after the upstream Banjo leak gate."""
from hashlib import sha256
from pathlib import Path
import re
import subprocess as sp
import sys
import zipfile

here = Path(__file__).resolve().parent
names = ('banjo', 'selector', 'config.json', 'icon.png', 'launch.sh')


def check(ok, reason):
    if not ok:
        raise SystemExit(reason)


def read(tree):
    ver = (tree/'version').read_text().strip()
    check(re.fullmatch('[a-f0-9]{7,40}', ver), 'Invalid version')
    sp.run(['git', 'diff', '--quiet', ver, '--', '.', '../kit-i18n', ':(exclude)pal/*.md'],
           cwd=here.parent, check=True)
    stage = tree/'stage'
    check(set(p.name for p in stage.iterdir()) == set(names), 'Unexpected stage contents')
    check(all(p.is_file() and not p.is_symlink() for p in stage.iterdir()), 'Unexpected file type')
    files = {name: (stage/name).read_bytes() for name in names}
    for name in names[2:]:
        src = here.parent/'miyoo' if name == 'icon.png' else here
        check(files[name] == (src/name).read_bytes(), name)
    for name in names[:2]:
        check(files[name][:5] == b'\x7fELF\x01' and files[name][18:20] == b'\x28\x00', 'Expected ARM ELF')
    check(ver.encode() in files['banjo'] and b'Banjo-Kazooie 0.1-pal' in files['banjo'], 'Build version')
    for name, data in files.items():
        check(not re.search(rb'xmpmeta|Photoshop|/Users/|/home/|/root/|/tree/|/src/', data, re.I), name)
    return files


if len(sys.argv) != 4:
    sys.exit('usage: package.py BUILD1 BUILD2 NEW_OUTPUT_DIR')
a, b, out = (Path(s).resolve() for s in sys.argv[1:])
check(a != b, 'Two private builds required')
files = read(a)
check(files == read(b), 'Rebuild mismatch')
sp.run([sys.executable, here/'inflate.py', a/'rom.z64', a/'decompressed.pal.z64'], check=True)
sp.run([sys.executable, here.parent/'tools/leak_scan.py', a/'rom.z64', a/'decompressed.pal.z64',
        '2048', *(a/'stage'/name for name in names)], check=True)
out.mkdir()
path = out/'BanjoKazooiePAL.zip'
prefix = 'App/BanjoKazooiePAL/'
with zipfile.ZipFile(path, 'x') as z:
    for name, data in files.items():
        entry = zipfile.ZipInfo(prefix+name, (2000, 1, 1, 0, 0, 0))
        entry.external_attr = (0o100755 if name in ('banjo', 'selector', 'launch.sh') else 0o100644) << 16
        z.writestr(entry, data, compress_type=zipfile.ZIP_DEFLATED, compresslevel=9)
with zipfile.ZipFile(path) as z:
    check(z.namelist() == [prefix+n for n in names], 'Archive allowlist')
    check(all(z.read(prefix+n) == files[n] for n in names), 'Archive verification')
sums = ''.join(f'{sha256(data).hexdigest()}  {prefix}{n}\n' for n, data in files.items())
sums += f'{sha256(path.read_bytes()).hexdigest()}  {path.name}\n'
(out/'SHA256SUMS').write_text(sums)
print(sums)
