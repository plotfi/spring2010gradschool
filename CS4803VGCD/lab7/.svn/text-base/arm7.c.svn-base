//#define ccode

#include <stdio.h>
#include <nds.h>

uint16 grabTouchInfo(uint32 command_)
{

#ifdef ccode
    uint16 result, result2;
    uint32 oldIME = REG_IME;

    SerialWaitBusy();
    
    REG_IME = 0;
    
    SerialWaitBusy();

    // Write the command and wait for it to complete
    REG_SPICNT = SPI_ENABLE | SPI_BAUD_2MHz | SPI_DEVICE_TOUCH | SPI_CONTINUOUS; //0x8A01;
    REG_SPIDATA = command_;
    SerialWaitBusy();

    // Write the second command and clock in part of the data
    REG_SPIDATA = 0;
    SerialWaitBusy();
    result = REG_SPIDATA;

    // Clock in the rest of the data (last transfer)
    REG_SPICNT = SPI_ENABLE | 0x201;
    REG_SPIDATA = 0;
    SerialWaitBusy();

    result2 = REG_SPIDATA >>3;

    REG_IME = oldIME;

    // Return the result
    return ((result & 0x7F) << 5) | result2;
    
#else

asm(
"sub    sp, sp, #8\n"
"str	r0, [fp, #-16]\n"
"mov	r3, #67108864\n"
"add	r3, r3, #520\n"
"ldr	r3, [r3, #0]\n"
"str	r3, [fp, #-8]\n"
);
SerialWaitBusy();
//"bl	SerialWaitBusy\n"
asm("mov	r3, #67108864\n"
"add	r3, r3, #520\n"
"mov	r2, #0\n"
"str	r2, [r3, #0]\n"
);
SerialWaitBusy();
//"bl	SerialWaitBusy\n"
asm("mov	r3, #67108864\n"
"add	r3, r3, #448\n"
"mvn	r2, #29952\n"
"sub	r2, r2, #254\n"
"strh	r2, [r3, #0]	@ movhi\n"
"mov	r3, #448\n"
"add	r3, r3, #67108866\n"
"ldr	r2, [fp, #-16]\n"
"mov	r2, r2, asl #16\n"
"mov	r2, r2, lsr #16\n"
"strh	r2, [r3, #0]	@ movhi\n");
SerialWaitBusy();
//"bl	SerialWaitBusy\n"
asm(
"mov	r3, #448\n"
"add	r3, r3, #67108866\n"
"mov	r2, #0\n"
"strh	r2, [r3, #0]	@ movhi\n"
);
SerialWaitBusy();
//"bl	SerialWaitBusy\n"
asm(
"mov	r3, #448\n"
"add	r3, r3, #67108866\n"
"ldrh	r3, [r3, #0]	@ movhi\n"
"strh	r3, [fp, #-12]	@ movhi\n"
"mov	r3, #67108864\n"
"add	r3, r3, #448\n"
"mvn	r2, #32000\n"
"sub	r2, r2, #254\n"
"strh	r2, [r3, #0]	@ movhi\n"
"mov	r3, #448\n"
"add	r3, r3, #67108866\n"
"mov	r2, #0\n"
"strh	r2, [r3, #0]	@ movhi\n"
);
SerialWaitBusy();
//"bl	SerialWaitBusy\n"
asm(
"mov	r3, #448\n"
"add	r3, r3, #67108866\n"
"ldrh	r3, [r3, #0]	@ movhi\n"
"mov	r3, r3, asl #16\n"
"mov	r3, r3, lsr #16\n"
"mov	r3, r3, lsr #3\n"
"strh	r3, [fp, #-10]	@ movhi\n"
"mov	r3, #67108864\n"
"add	r3, r3, #520\n"
"ldr	r2, [fp, #-8]\n"
"str	r2, [r3, #0]\n"
"ldrh	r3, [fp, #-12]\n"
"and	r3, r3, #127\n"
"mov	r3, r3, asl #5\n"
"mov	r3, r3, asl #16\n"
"mov	r2, r3, lsr #16\n"
"ldrh	r3, [fp, #-10]\n"
"orr	r3, r2, r3\n"
"mov	r3, r3, asl #16\n"
"mov	r3, r3, lsr #16\n"
"mov	r3, r3, asl #16\n"
"mov	r3, r3, lsr #16\n"
"mov	r0, r3\n");


/*

Broken:
asm("sub    sp, sp, #8");

    asm("str	r0, [fp, #-16]");

    asm("mov    r4, #67108864");
    asm("add    r4, r4, #520");
    asm("ldr    r4, [r4, #0]");

    asm("str	r4, [fp, #-8]");
    
    
    SerialWaitBusy();
    
    asm("mov    r5, #67108864");
    asm("add    r5, r5, #520");
    asm("mov    r8, #0");
    asm("str    r8, [r5, #0]");
    
    SerialWaitBusy();

    asm("mov    r5, #67108864");
    asm("add    r5, r5, #448");
    asm("mvn    r8, #29952");
    asm("sub    r8, r8, #254");
    asm("strh    r8, [r5, #0]");

    asm("mov    r5, #448");
    asm("add    r5, r5, #67108866");
    //asm("mov    r8, r0");
    asm ("MOV r8, %[command]":[command]"=r"(command_):);
    asm("mov    r8, r8, asl #16");
    asm("mov    r8, r8, lsr #16");
    asm("strh    r8, [r5, #0]");
    
    SerialWaitBusy();

    asm("mov    r5, #448");
    asm("add    r5, r5, #67108866");
    asm("mov    r8, #0");
    asm("strh    r8, [r5, #0]");
    
    SerialWaitBusy();

    asm("mov    r5, #448");
    asm("add    r5, r5, #67108866");
    asm("ldrh    r6, [r5, #0]");

    asm("mov    r5, #67108864");
    asm("add    r5, r5, #448");
    asm("mvn    r8, #32000");
    asm("sub    r8, r8, #254");
    asm("strh    r8, [r5, #0]");

    asm("mov  r5, #448");
    asm("add  r5, r5, #67108866");
    asm("mov  r8, #0");
    asm("strh r8, [r5, #0]");
    
    SerialWaitBusy();

    asm("mov    r5, #448");
    asm("add    r5, r5, #67108866");
    asm("ldrh    r5, [r5, #0]");
    asm("mov    r5, r5, asl #16");
    asm("mov    r5, r5, lsr #16");
    asm("mov    r7, r5, lsr #3");

    asm("mov    r5, #67108864");
    asm("add    r5, r5, #520");
    asm("str    r4, [r5, #0]");

    asm("and    r6, r6, #127");
    asm("mov    r6, r6, asl #5");
    asm("mov    r6, r6, asl #16");
    asm("mov    r8, r6, lsr #16");
    asm("orr    r7, r8, r7");
    asm("mov    r7, r7, asl #16");
    asm("mov    r7, r7, lsr #16");
    asm("mov    r7, r7, asl #16");
    asm("mov    r7, r7, lsr #16");

    asm("mov    r0, r7");
    */
    
    /*uint16 result_;
    
    asm ("MOV %[result], r7":[result]"=r"(result_):);
    
    return result_;*/
    
    
#endif
    
    
}

int main()
{

#ifdef ccode

    int copyToAddressX = 0x02400010;
    int copyToAddressY = 0x02400004;
    volatile int* Xreg= (int *) copyToAddressX;
    volatile int* Yreg= (int *) copyToAddressY; 

    while(1)
    {
        *Xreg = grabTouchInfo(TSC_MEASURE_X);
        *Yreg = grabTouchInfo(TSC_MEASURE_Y);
        
    }
#else

    asm("BB0:");
    
    asm("mov r5, #37748736");
    asm("add r5, r5, #16");

    asm("mov r7, #37748736");
    asm("add r7, r7, #4");
    
    asm("mov r0, #208");
    asm("bl  grabTouchInfo");
    asm("mov r3, r0");
    asm("mov r2, r3");
    asm("str r2, [r5, #0]");
    
    asm("mov r0, #144");
    asm("bl  grabTouchInfo");
    asm("mov r3, r0");
    asm("mov r2, r3");
    asm("str r2, [r7, #0]");
    
    asm("b BB0");

#endif

    return 0;
}
