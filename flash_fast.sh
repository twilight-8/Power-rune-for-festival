#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
case "${1:-}" in
  P[1-5]|Master) image="Firmware/NY2027_$1.hex" ;;
  *) echo 'bash flash_fast.sh P1|P2|P3|P4|P5|Master --check|--probe|--flash' >&2; exit 2 ;;
esac
mode=${2:---check}
case "$mode" in
  --check|--probe|--flash) ;;
  *) exit 2 ;;
esac
echo "目标 $1  $image"
grep -F "  $image" SHA256SUMS | sha256sum --check
root="$HOME/.local/stm32-toolchain/usr"
if [[ -x "$root/bin/openocd" ]]; then
    export LD_LIBRARY_PATH="$root/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
    launch=("$root/bin/openocd" -s "$root/share/openocd/scripts")
else
    launch=(openocd)
fi
launch+=(-f interface/jlink.cfg -c 'transport select swd'
         -c 'gdb_port disabled; tcl_port disabled; telnet_port disabled')
# Keep the stock STM32 clock initialization, without its two SWD speed increases.
export NY_WRITE_KHZ="${NY_WRITE_KHZ:-1000}"
case "$NY_WRITE_KHZ" in 100|250|500|1000|2000) ;; *) echo "Invalid NY_WRITE_KHZ" >&2; exit 2;; esac
echo "SWD connect 100 kHz, programming $NY_WRITE_KHZ kHz"
cpu=(-f target/stm32f4x.cfg -c 'adapter speed 100' -c 'reset_config none' -c '
foreach ev {reset-start reset-init} {
    set handler [stm32f4x.cpu cget -event $ev]
    regsub -all {adapter speed [0-9]+} $handler {adapter speed 100} handler
    if {$ev eq "reset-init"} {
        append handler "; adapter speed $::env(NY_WRITE_KHZ)"
    }
    stm32f4x.cpu configure -event $ev $handler
}')
# Access only the MEM-AP before Cortex-M examination. No reset or halt here.
ap=(-c 'source [find target/swj-dp.tcl]
source [find mem_helper.tcl]
swj_newdap chip cpu -irlen 4 -expected-id 0x2ba01477
dap create chip.dap -chain-position chip.cpu
target create chip.ap mem_ap -dap chip.dap -ap-num 0
reset_config none
adapter speed 100')
if [[ "$mode" == --check ]]; then
    "${launch[@]}" "${ap[@]}" -c shutdown
    "${launch[@]}" "${cpu[@]}" -c 'foreach ev {reset-start reset-init} {
        if {[string first {adapter speed 100} [stm32f4x.cpu cget -event $ev]] < 0} {error "speed check failed"}
    }
    if {[string first "; adapter speed $::env(NY_WRITE_KHZ)" [stm32f4x.cpu cget -event reset-init]] < 0} {error "write speed check failed"}
    echo [stm32f4x.cpu cget -event reset-init]' -c shutdown
    exit
fi
if [[ "$mode" == --flash ]]; then
    echo '请核对板位，主从均为 STM32F405RG，SW2 应处于 OFF，电机动力电源应已断开。'
fi
# The trial firmware sleeps between SysTick interrupts. OpenOCD normally sets
# DBG_SLEEP after Cortex-M examination, which can be too late. Prepare it first.
state=$(mktemp)
cleanup() {
    local saved
    if [[ -s "$state" ]]; then
        saved=$(cat "$state")
        if [[ "$saved" == 0 ]]; then
            "${launch[@]}" "${ap[@]}" -c init -c '
            if {([mrw 0xe0042000] & 0xfff) != 0x413} {error "device changed"}
            mmw 0xe0042004 0 1
            if {[mrw 0xe0042004] & 1} {error "DBG_SLEEP restore failed"}
            echo "DBG_SLEEP restored"' -c shutdown || echo '未能恢复临时调试位，断电重启可清除。' >&2
        fi
    fi
    rm -f -- "$state"
}
trap cleanup EXIT
export BUFF_DEBUG_STATE="$state"
"${launch[@]}" "${ap[@]}" -c init -c '
set id [mrw 0xe0042000]
if {($id & 0xfff) != 0x413 || [mrh 0x1fff7a22] != 1024} {error "Unexpected STM32 device ID $id"}
set vec [mrw 0x08000004]
echo "Device ID $id, current reset vector $vec"
set saved [expr {[mrw 0xe0042004] & 1}]
set fp [open $::env(BUFF_DEBUG_STATE) w]
puts $fp $saved
close $fp
mmw 0xe0042004 1 0
if {([mrw 0xe0042004] & 1) == 0} {error "DBG_SLEEP not set"}
echo "DBG_SLEEP enabled"
' -c shutdown
# Do not set any extra DBGMCU low-power or watchdog bits during examination.
cpu+=(-c 'stm32f4x.cpu configure -event examine-end {}' -c init -c '
if {![stm32f4x.cpu was_examined]} {error "Cortex-M examination failed"}
if {([mrw 0xe0042000] & 0xfff) != 0x413} {error "wrong device"}
foreach addr {0xe000ed00 0xe000ed04 0xe000ed08 0x08000004} {
    echo "$addr [mrw $addr]"
}
echo "SWD probe OK"')
if [[ "$mode" == --probe ]]; then
    "${launch[@]}" "${cpu[@]}" -c 'poll off' -c shutdown
else
    "${launch[@]}" "${cpu[@]}" -c "program $image verify reset exit"
fi
