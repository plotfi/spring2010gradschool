arm-eabi-gcc -O0 -c arm7.c -o arm7.o -I C:\devKitPro\libnds\include -DARM7 -Dccode
arm-eabi-gcc -o arm7.elf arm7.o -LC:\devKitPro\libnds\lib -lnds7 -specs=ds_arm7.specs
arm-eabi-objcopy -O binary arm7.elf arm7.bin
arm-eabi-gcc -c arm9.c -o arm9.o -I C:\devKitPro\libnds\include -DARM9 -Dccode
arm-eabi-gcc -o arm9.elf arm9.o -LC:\devKitPro\libnds\lib -lnds9 -specs=ds_arm9.specs
arm-eabi-objcopy -O binary arm9.elf arm9.bin

ndstool -7 arm7.bin -9 arm9.bin -c puyan7_c.nds

rm arm7.o
rm arm7.elf
rm arm7.bin

rm arm9.o
rm arm9.elf
rm arm9.bin