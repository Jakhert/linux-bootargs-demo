Set-Location "$PSScriptRoot\..\images"

qemu-system-arm.exe `
  -M vexpress-a9 `
  -m 256M `
  -nographic `
  -audio none `
  -kernel u-boot `
  -device loader,file=zImage,addr=0x60008000,force-raw=on `
  -device loader,file=vexpress-v2p-ca9.dtb,addr=0x61000000,force-raw=on `
  -device loader,file=uInitrd,addr=0x62000000,force-raw=on
