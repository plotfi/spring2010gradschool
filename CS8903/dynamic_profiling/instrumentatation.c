// Author: Puyan Lotfi <puyan@gatech.edu>

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "loopstack.h"
#include "statistics.h"

extern int loopstack_size;

void OnLoopEntry(uint64_t loopid, uint64_t funcid, char* loopName, char* parentLoopName, char* functionName)
{
    ProvideLoopStats(loopid, loopName, parentLoopName, functionName, LOOPENTRY);
    PushLoopStack(loopid, funcid, loopName, parentLoopName, functionName);

    #if DEBUG
    printf("\nPUSH LOOP %s", loopName);
    PrintLoopStack();
    #endif
}

void OnLoopIterate(uint64_t loopid, uint64_t funcid, char* loopName, char* parentLoopName, char* functionName)
{
    ProvideLoopStats(loopid, loopName, parentLoopName, functionName, LOOPITERATE);

    #if DEBUG
    printf("\nITER LOOP  %s", loopName);
    #endif
}

void OnLoopExit(uint64_t loopid, uint64_t funcid, char* loopName, char* parentLoopName, char* loopName_dest, char* parentLoopName_dest, char* functionName)
{
    ProvideLoopStats(loopid, loopName, parentLoopName, functionName, LOOPEXIT);
    PopLoopStack(loopid, funcid, loopName_dest, parentLoopName_dest, functionName);

    #if DEBUG
    printf("\nPOP  LOOP %s", loopName);
    PrintLoopStack();
    #endif
}

