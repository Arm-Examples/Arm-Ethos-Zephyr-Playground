#!/bin/bash
# run.sh - Run the built Zephyr firmware on the FVP simulator

# Check if the build output exists
if [ ! -f "./build/zephyr/zephyr.elf" ]; then
  echo "Error: Build output not found. Please run the build command first."
  exit 1
fi

FVP_Corstone_SSE-300_Ethos-U55 \
  -a ./build/zephyr/zephyr.elf \
  --simlimit 6000 \
  -q \
  -C mps3_board.visualisation.disable-visualisation=1 \
  -C mps3_board.uart0.shutdown_on_eot=1 \
  -C mps3_board.telnetterminal0.start_telnet=0 \
  -C mps3_board.telnetterminal1.start_telnet=0 \
  -C mps3_board.telnetterminal2.start_telnet=0 \
  -C mps3_board.telnetterminal5.start_telnet=0 \
  -C mps3_board.uart0.out_file=- \
  -C mps3_board.uart0.unbuffered_output=1 \
  -C cpu0.CFGITCMSZ=0xF \
  -C cpu0.CFGDTCMSZ=0xE \
  -C cpu0.INITTCMEN=0x3    # ITCM+DTCM enabled (default anyway)