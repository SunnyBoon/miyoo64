#!/usr/bin/env bash
# Run in a new private build directory. Never stage generated C, ROMs or test evidence.
set -euo pipefail
cd "$(dirname "$0")/.."
: "${N64RECOMP:?path to N64Recomp checkout}" "${ROM_DIR:?folder with NPO{D,F,I,S}.z64}"
recomp=$(realpath "$N64RECOMP")
pin=ffb39cdad1da5de07eaaa48bd1db4a89a7986771
test "$(git -C "$recomp" rev-parse HEAD)" = "$pin"
git -C "$recomp" diff --quiet "$pin" --
test -x "$recomp/build/N64Recomp"
version=$(git rev-parse --short HEAD)
tree=$(realpath -m "${1:?new working directory}")
mkdir "$tree"
cp -r hh "$tree/runtime"
patch --batch --fuzz=0 -p1 -d "$tree/runtime" <pal/runtime.patch
mkdir "$tree/stage"
cp pal/app/{launch.sh,config.json} miyoo/icon.png "$tree/stage/"
printf '%s\n' "$version" >"$tree/version"
export PYTHONDONTWRITEBYTECODE=1
for d in D F I S; do
    python3 -B pal/gen.py "$d" "$ROM_DIR/NPO$d.z64" "$tree/$d" "$recomp/build/N64Recomp"
done
docker run --network none --rm -u "$(id -u):$(id -g)" -v "$PWD/..:/src:ro" -v "$tree:/tree" -w /tree \
    -e JOBS="${JOBS:-3}" "${IMAGE:-conker-m53-arm}" bash -euc '
    export LC_ALL=C SOURCE_DATE_EPOCH=946684800
    tc=/opt/miyoomini-toolchain/usr/bin/arm-linux-gnueabihf-
    for d in D F I S; do
        # Same rasterizer for all four cartridges. No profile-specific code in gfx_soft.c.
        if [ "$d" != D ]; then
            mkdir -p "build/$d/hh"
            cp build/D/hh/gfx_gfx_soft.o "build/$d/hh/"
        fi
        make -f /src/pokemon-stadium/pal/Makefile RUNTIME=/tree/runtime PLAT=miyoo GEN="$d" \
            BUILD_DIR="build/$d" HH_VERSION="$(cat version)" REGION="$(echo -n "$d" | od -An -tu1 | tr -d " ")" -j"$JOBS" all selector
        "${tc}strip" -o "stage/NPO$d" "build/$d/pokestadium"
    done
    "${tc}strip" -o stage/selector selector
'
