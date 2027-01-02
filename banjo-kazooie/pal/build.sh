#!/usr/bin/env bash
# Private tree, including any ROM-derived files. Never package the tree itself.
set -euo pipefail
cd "$(dirname "$0")/.."
tree=$(realpath -m "${1:?new private build directory}")
rom=$(realpath "${2:?NBKP .z64}")
ver=$(git rev-parse --short HEAD)
mkdir "$tree"
git clone -q "${BK_SOURCE:-https://gitlab.com/banjo.decomp/banjo-kazooie}" "$tree/src"
git -C "$tree/src" checkout -q e8d31fa53645616fcac6e051543222b973a2edb0
git -C "$tree/src" submodule update --init --recursive -q lib/ultralib
git -C "$tree/src" apply --whitespace=nowarn "$PWD/decomp.patch"
patch --batch -l --fuzz=0 -p1 -d "$tree/src" <pal/game.patch
cp -r hh "$tree/src/"
patch --batch --fuzz=0 -p1 -d "$tree/src/hh" <pal/runtime.patch
cp pal/bk_menu.c "$tree/src/hh/"
cp pal/{bk_menu,language,miyoo_remap_locale}.h ../kit-i18n/{miyoo_common_text.h,miyoo_utf8.h,miyoo_glyph.inc} "$tree/src/hh/kit/platform/"
ln -s "$rom" "$tree/rom.z64"
python3 -B pal/inflate.py "$rom" "$tree/decompressed.pal.z64"
mkdir "$tree/stage"
cp pal/{launch.sh,config.json} miyoo/icon.png "$tree/stage/"
printf '%s\n' "$ver" >"$tree/version"
docker run --network none --rm -u "$(id -u):$(id -g)" -v "$PWD/..:/src:ro" \
    -v "$tree/src:/tree" -v "$tree/stage:/stage" -w /tree -e VERSION_ID="$ver" -e JOBS="${JOBS:-3}" \
    "${IMAGE:-conker-m53-arm}" bash -euc '
    export LC_ALL=C SOURCE_DATE_EPOCH=946684800
    make -f hh/Makefile.handheld PLAT=miyoo HH_VERSION="$VERSION_ID" HH_RELEASE=0.1-pal -j"$JOBS"
    /opt/miyoomini-toolchain/usr/bin/arm-linux-gnueabihf-strip -o /stage/banjo build/hh-miyoo/banjo
    bash /src/banjo-kazooie/pal/selector.sh /stage/selector
'
