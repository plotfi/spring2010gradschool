//#define ccode

#include <nds.h>
#include <stdio.h>

int main()
{
    PrintConsole topScreen;
    
    videoSetMode(MODE_0_2D);
    videoSetModeSub(MODE_0_2D);
    
    vramSetBankA(VRAM_A_MAIN_BG);
    vramSetBankC(VRAM_C_SUB_BG);

    consoleInit(&topScreen, 3,BgType_Text4bpp, BgSize_T_256x256, 31, 0, true, true);

    consoleSelect(&topScreen);

#ifdef ccode
    int copyToAddressX = 0x02400010;
    int copyToAddressY = 0x02400004;
    volatile int* Xreg= (int *) copyToAddressX;
    volatile int* Yreg= (int *) copyToAddressY; 

    while(1)
    {
        int xtmp = *Xreg;
        int ytmp = *Yreg;
        xtmp = ((xtmp & 0xFF0) >> 4) + ((0x00F & xtmp));
        ytmp = ((ytmp & 0xF00) >> 4) + ((0x00F & ytmp));
        
        iprintf ("\x1b[5;0H X:  %d  ", xtmp);
        iprintf ("\x1b[6;0H Y:  %d  ", ytmp);
        iprintf ("\x1b[7;0H By Puyan Lotfi (c)");
        *Xreg = 0;
        *Yreg = 0;
        swiWaitForVBlank();
    }
    
#else

    asm("BB0:");

    asm("mov r5, #37748736");
    asm("add r5, r5, #16");

    asm("mov r7, #37748736");
    asm("add r7, r7, #4");

    asm("ldr r5, [r5, #0]");
    asm("ldr r7, [r7, #0]");

    asm("mov r6, r5, lsr #4");
    //asm("mov r5, r5, asl #4");

    asm("and r5, r5, #15");
    asm("add r5, r6, r5");

    asm("mov r6, r7, lsr #4");
    //asm("mov r7, r7, asl #4");

    asm("and r7, r7, #15");
    asm("add r7, r6, r7");

    int tmp_;

    asm ("MOV %[tmp], R5":[tmp]"=r"(tmp_):);
    iprintf ("\x1b[5;0H X:  %d  ", tmp_);

    asm ("MOV %[tmp], R7":[tmp]"=r"(tmp_):);
    iprintf ("\x1b[6;0H Y:  %d  ", tmp_);
    
    iprintf ("\x1b[7;0H By Puyan Lotfi (asm)");


    asm("mov r5, #37748736");
    asm("add r5, r5, #16");

    asm("mov r7, #37748736");
    asm("add r7, r7, #4");

    asm("mov r6, #0");

    asm("str r6, [r5, #0]");
    asm("str r6, [r7, #0]");

    swiWaitForVBlank();
        
    asm("b BB0");
    
#endif
    
    return 0;
}
