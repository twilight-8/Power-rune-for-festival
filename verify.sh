#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
export PATH="$HOME/.local/stm32-toolchain/usr/bin:$PATH"
mkdir -p build/mock
for f in main can bsp_ws2812;do touch "build/mock/$f.h";done
cc -std=c99 -Ibuild/mock -I. -Iassets -IMaster/bsp -IMaster/application -IMaster/config tools/test.c -lm -o build/test
build/test
python3 tools/verify.py
for board in Master P{1..5};do bash flash.sh "$board" --check >build/"$board".log 2>&1;done
