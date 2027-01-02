#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
tc=/opt/miyoomini-toolchain/usr
sys=$tc/arm-linux-gnueabihf/sysroot/usr
"$tc/bin/arm-linux-gnueabihf-gcc" -std=gnu11 -Wall -O2 -march=armv7ve+neon-vfpv4 -mfloat-abi=hard \
    -I"$sys/include/SDL" -I../hh/kit/platform -D_REENTRANT -o "$1" select.c glyph.c -L"$sys/lib" -Wl,-rpath-link,"$sys/lib" -lSDL -lrt -s
