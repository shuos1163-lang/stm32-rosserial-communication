#!/bin/bash
set -e

source /opt/ros/noetic/setup.bash

PORT="${1:-}"
BAUD="${2:-57600}"

if [ -z "$PORT" ]; then
    # /tmp/ttySTM32 is created by codex_vm_stm32_serial.sh when Windows exposes COM5 over TCP.
    # ttyS1 is VMware serial1 mapped to Windows COM5.
    # ttyUSB/ttyACM are used when the USB serial adapter is passed through directly.
    for dev in /tmp/ttySTM32 /dev/ttyS1 /dev/ttyUSB0 /dev/ttyUSB1 /dev/ttyACM0 /dev/ttyACM1; do
        if [ -e "$dev" ]; then
            PORT="$dev"
            break
        fi
    done
fi

if [ -z "$PORT" ]; then
    echo "No serial device found. Check TCP bridge/VMware COM5 mapping or run: ls /tmp/ttySTM32 /dev/ttyS* /dev/ttyUSB* /dev/ttyACM*"
    exit 1
fi

echo "Starting rosserial on $PORT at $BAUD baud"
rosrun rosserial_python serial_node.py _port:="$PORT" _baud:="$BAUD"
