// Puyan Lotfi
// Nintendo DS Calculator
// CS4803DGC
// Prof Hyesoon Kim

#include <nds.h>
#include <stdio.h>

volatile int frame = 0;

void Vblank()
{
    frame++;
}

int main(void)
{
    irqSet(IRQ_VBLANK, Vblank);
    consoleDemoInit();
    
    asm ("MOV R4, #0x0000"); // counter
    asm ("MOV R5, #0x0000"); // button pressed
    
    // Loop Start
    asm ("BB:");
    
    asm ("CMP R5, #3");
    asm ("BLE BB0");
    asm ("MOV R5, #0");        
    
    asm ("BB0:");
    swiWaitForVBlank();
    asm ("MOV R0, #0x4000000");
    asm ("ADD R0, #0x130");
    asm ("LDR R2, [R0]");
    asm ("MOV R6, R2");
    
    // Add 1:
    // if 
    asm ("MOV R6, R2");
    asm ("AND R6, R6, #1");
    asm ("CMP R6, #0");
    asm ("BNE BB1");
    // &&
    asm ("CMP R5, #0");
    asm ("BNE BB1");
    // then
    asm ("ADD R4, #0x1");
    asm ("B BB4");
    
    // Subtract 1:
    // if
    asm ("BB1:");
    asm ("MOV R6, R2");
    asm ("AND R6, R6, #2");
    asm ("CMP R6, #0");
    asm ("BNE BB2");
    // &&
    asm ("CMP R5, #0");
    asm ("BNE BB2");
    // then
    asm ("SUB R4, #0x1");
    asm ("B BB4");
    
    // Add 10:
    // if
    asm ("BB2:");
    asm ("MOV R6, R2");
    asm ("AND R6, R6, #64");
    asm ("CMP R6, #0");
    asm ("BNE BB3");
    // &&
    asm ("CMP R5, #0");
    asm ("BNE BB3");
    // then
    asm ("ADD R4, #0xA");
    asm ("B BB4");
    
    // Subtract 10:
    // if
    asm ("BB3:");
    asm ("MOV R6, R2");
    asm ("AND R6, R6, #128");
    asm ("CMP R6, #0");
    asm ("BNE BB5");
    // &&
    asm ("CMP R5, #0");
    asm ("BNE BB5");
    // then
    asm ("SUB R4, #0xA");
    asm ("B BB4");
    
    
    // Right Shift:
    // if
    asm ("BB5:");
    asm ("MOV R6, R2");
    asm ("AND R6, R6, #16");
    asm ("CMP R6, #0");
    asm ("BNE BB6");
    // &&
    asm ("CMP R5, #0");
    asm ("BNE BB6");
    // then
    asm ("mov R4, R4, asr #1");
    asm ("B BB4");
    
    // Left Shift:
    // if
    asm ("BB6:");
    asm ("MOV R6, R2");
    asm ("AND R6, R6, #32");
    asm ("CMP R6, #0");
    asm ("BNE BB7");
    // &&
    asm ("CMP R5, #0");
    asm ("BNE BB7");
    // then
    asm ("mov R4, R4, asl #1");
    asm ("B BB4");
    
    // Reset to zer0:
    // if
    asm ("BB7:");
    asm ("MOV R6, R2");
    asm ("AND R6, R6, #8");
    asm ("CMP R6, #0");
    asm ("BNE BB4");
    // &&
    asm ("CMP R5, #0");
    asm ("BNE BB4");
    // then
    asm ("mov R4, #0");
    asm ("B BB4");
    
    // Increment button presses:
    asm ("BB4:");
    asm ("ADD R5, R5, #1");
    
    int counter_ = 0;
    asm ("MOV %[counter], R4":[counter]"=r"(counter_):);
    iprintf("\x1b[6;0HPuyan's Counter:  %d  ", counter_);

    asm ("B BB"); // Loop

    return 0;
}
