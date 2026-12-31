#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
export PATH="$HOME/.local/stm32-toolchain/usr/bin:$PATH"
cc=arm-none-eabi-gcc
arch=(-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)
mkdir -p build Firmware
node tools/render.cjs
for dir in Master Leaf; do
 flags=(-std=c99 -Os -Wall -ffunction-sections -fdata-sections -DUSE_HAL_DRIVER -DSTM32F405xx -I. -Iassets -I"$dir"/{Core/Inc,bsp,application,config} -IDrivers/CMSIS/Include -IDrivers/CMSIS/Device/ST/STM32F4xx/Include -IDrivers/STM32F4xx_HAL_Driver/Inc)
 objects=()
 for src in "$dir"/{application,bsp,Core/Src}/*.c Drivers/STM32F4xx_HAL_Driver/Src/*.c Drivers/CMSIS/Device/ST/STM32F4xx/Source/Templates/gcc/startup_stm32f405xx.s; do
  obj="build/${dir}_${src##*/}.o"
  "$cc" "${arch[@]}" "${flags[@]}" -c "$src" -o "$obj"
  objects+=("$obj")
 done
 names=(Master)
 if [[ $dir == Leaf ]];then names=(P1 P2 P3 P4 P5);fi
 for id in "${names[@]}";do
   extra=()
   if [[ $dir == Leaf ]];then
     "$cc" "${arch[@]}" -DMOVIE="\"assets/$id.bin\"" -c Leaf/frames.S -o build/movie.o
     extra=(build/movie.o)
   fi
   "$cc" "${arch[@]}" -nostartfiles --specs=nano.specs --specs=nosys.specs -Tstm32f405rg.ld -Wl,--gc-sections "$("$cc" "${arch[@]}" -print-file-name=crti.o)" "${objects[@]}" "${extra[@]}" "$("$cc" "${arch[@]}" -print-file-name=crtn.o)" -lm -o "build/$id.elf"
   arm-none-eabi-size "build/$id.elf"
   arm-none-eabi-objcopy --gap-fill 0 -O ihex "build/$id.elf" "Firmware/NY2027_$id.hex"
 done
done
sha256sum Firmware/NY2027_*.hex >SHA256SUMS
