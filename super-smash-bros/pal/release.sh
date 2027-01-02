#!/usr/bin/env bash
# Build from the tracked port, scan all physical NALP files, package only the app.
set -euo pipefail
cd "$(dirname "$0")/.."
rom=$(realpath "${1:?PAL .z64 file}")
out=$(realpath -m "${2:?new output directory}")
test "$(sha1sum <"$rom" | cut -d' ' -f1)" = 6ee8a41fef66280ce3e3f0984d00b96079442fb9
git diff --exit-code HEAD -- port tools pal miyoo ../kit-i18n
git ls-files --error-unmatch pal/*.{h,sh} pal/config.json miyoo/icon.png >/dev/null
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
stage=$work/SmashPAL
mkdir "$stage"
docker run --network none --rm -u "$(id -u):$(id -g)" -v "$PWD:/src" -v "$PWD/../kit-i18n:/kit-i18n:ro" \
    -w /src -v "$stage:/out" -e JOBS="${JOBS:-2}" "${IMAGE:-conker-m53-arm}" bash -euc '
    export LC_ALL=C SOURCE_DATE_EPOCH=946684800
    make -C port PLAT=miyoo PAL=1 -j"$JOBS"
    /opt/miyoomini-toolchain/usr/bin/arm-linux-gnueabihf-strip -o /out/ssb64 port/build/miyoo-pal/ssb64'
PAL=1 sh tools/check_provenance.sh miyoo
BIN=port/build/miyoo-pal/ssb64
echo "--- gate 2: save-state region ---"
BAD=$(readelf -rW "$BIN" | awk '$3 == "R_ARM_COPY" { print $5 }' | grep -vxE 'stdin(@.*)?|stdout(@.*)?|stderr(@.*)?' || true)
[ -z "$BAD" ] || { echo "FAIL: R_ARM_COPY of: $BAD"; exit 1; }
nm "$BIN" | python3 -c '
import sys
s = {}
for l in sys.stdin:
    f = l.split()
    if len(f) == 3: s[f[2].split("@")[0]] = int(f[0], 16)
r = [(s.get("__gamedata_start"), s.get("__gamedata_end")), (s.get("__gamebss_start"), s.get("__gamebss_end"))]
if None in r[0] + r[1]: sys.exit("FAIL: no save-state range symbols")
for k in ("stdin", "stdout", "stderr", "environ", "__environ"):
    if k in s and any(a <= s[k] < b for a, b in r): sys.exit("FAIL: %s inside a save-state range" % k)
print("ok: stdio copies only, outside the include list (data %d KB, bss %d KB)" % ((r[0][1] - r[0][0]) // 1024, (r[1][1] - r[1][0]) // 1024))
'
cp pal/{launch.sh,config.json} miyoo/icon.png "$stage/"
if grep -ilaE 'xmpmeta|Photoshop|/Users/|/home/|/root/|/Volumes/' "$stage"/*; then exit 1; fi
cc -O2 -DSSB_PAL -Iport/hh -o "$work/dump" tools/reloc_dump.c port/hh/romdata.c port/hh/bs/vpk0.c
mkdir "$work/reloc"
SSB64_ROM="$rom" "$work/dump" "$work/reloc"
python3 tools/leak_scan.py --budget-kb 144 --rom "$rom" --reloc-dir "$work/reloc" "$stage"/*
python3 - "$stage" "$out" <<'PY'
from pathlib import Path
import hashlib,sys,zipfile
stage,out=map(Path,sys.argv[1:])
files=['config.json','icon.png','launch.sh','ssb64']
assert sorted(x.name for x in stage.iterdir())==files
out.mkdir()
archive=out/'SmashPALFidelityTest.zip'
with zipfile.ZipFile(archive,'x') as z:
    for name in files:
        entry=zipfile.ZipInfo('App/SmashPALFidelityTest/'+name,(2000,1,1,0,0,0))
        entry.external_attr=(0o100755 if name in ('ssb64','launch.sh') else 0o100644)<<16
        z.writestr(entry,(stage/name).read_bytes(),compress_type=zipfile.ZIP_DEFLATED,compresslevel=9)
with zipfile.ZipFile(archive) as z:
    assert z.testzip() is None
    assert all(z.read('App/SmashPALFidelityTest/'+name)==(stage/name).read_bytes() for name in files)
digest=hashlib.sha256(archive.read_bytes()).hexdigest()
(out/'SHA256SUMS').write_text(digest+'  '+archive.name+'\n')
print(digest,archive)
PY
