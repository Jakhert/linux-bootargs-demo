#!/bin/bash
cd "$(dirname "$0")/../images"

qemu-system-arm \
  -M vexpress-a9 \
  -m 256M \
  -nographic \
  -audio none \
  -kernel u-boot \
  -device loader,file=zImage,addr=0x60008000,force-raw=on \
  -device loader,file=vexpress-v2p-ca9.dtb,addr=0x61000000,force-raw=on \
  -device loader,file=uInitrd,addr=0x62000000,force-raw=on
