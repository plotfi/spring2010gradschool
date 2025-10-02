#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "loopstack.h"

int loopstack_size = 0;
int max_loopstack_size = 0;
//static LoopNode* GlobalLoopStack = NULL;

LoopNode GlobalLoopStack[600];

LoopNode* __attribute__((always_inline)) newLoopNode()
{
    LoopNode* currLoop = (LoopNode*) malloc(sizeof(LoopNode));
    //printf("Loopstack height: %d\n", loopstack_size);

    if (!currLoop) error("newLoopNode() OUT OF MEMORY");

    currLoop->next           = NULL;
    currLoop->basicblock     = NULL;
    currLoop->loopName       = NULL;
    currLoop->parentLoopName = NULL;
    currLoop->functionName   = NULL;

    if (offsetof(LoopNode, functionName) + sizeof(currLoop->functionName) != sizeof(LoopNode))
    {
        fprintf(stderr, "Warning: LoopNode is misaligned or not fully initialized at %s:%d\n", __FILE__, __LINE__);
    }

    return currLoop;
}

void __attribute__((always_inline)) initLoopNode(LoopNode** loop, char* basicblock, uint64_t loopid, uint64_t funcid, char* loopName, char* parentLoopName, char* functionName)
{
    LoopNode* currLoop = NULL;
    if (!loop || !*loop) return;

    currLoop                 = *loop;
    currLoop->basicblock     = basicblock;
    currLoop->loopid         = loopid;
    currLoop->funcid         = funcid;
    currLoop->loopName       = loopName;
    currLoop->parentLoopName = parentLoopName;
    currLoop->functionName   = functionName;

    if (offsetof(LoopNode, functionName) + sizeof(currLoop->functionName) != sizeof(LoopNode))
    {
        fprintf(stderr, "Warning: LoopNode is misaligned or not fully initialized at %s:%d\n", __FILE__, __LINE__);
    }
}

void PrintLoopStack()
{
    LoopNode* currLoop = GlobalLoopStack;
    int i = 0;
    int stack_count = 0;
    int currStackSize = loopstack_size;

    if ((!currStackSize || !currLoop) && IMPLICIT_EMPTY_LOOP_STACK_PRINTOUT) return;

    printf("Loop Stack(%d)", currStackSize);

    //while (currLoop)
    for (i = 0; i < loopstack_size; i++)
    {
        //if (!(stack_count % 10)) printf("\n");
        //stack_count++;
        //printf("[%s]->", currLoop->loopName);
        //currLoop = currLoop->next;

        printf("[%s]->", GlobalLoopStack[i].loopName);
    }

    printf("//\n");
}

void __attribute__((always_inline)) PushLoopStack(uint64_t loopid, uint64_t funcid, char* loopName, char* parentLoopName, char* functionName)
{
    ChkLoopStack();

    LoopNode* currLoop = NULL;

    if (!loopName) return;

    //currLoop = newLoopNode();
    //initLoopNode(&currLoop, "", loopName, parentLoopName, functionName);
    //currLoop->next = GlobalLoopStack;
    //GlobalLoopStack = currLoop;
    //loopstack_size++;

    ////
    currLoop = &GlobalLoopStack[loopstack_size];
    initLoopNode(&currLoop, "", loopid, funcid, loopName, parentLoopName, functionName);
    loopstack_size++;
    ////

    ChkLoopStack();

    max_loopstack_size = loopstack_size > max_loopstack_size ? loopstack_size : max_loopstack_size;
}

void __attribute__((always_inline)) PopLoopStack(uint64_t loopid, uint64_t funcid, char* loopName, char* parentLoopName, char* functionName)
{
    ChkLoopStack();

    while (0 < loopstack_size &&
            (GlobalLoopStack[loopstack_size - 1].loopid != loopid ||
             GlobalLoopStack[loopstack_size -1].funcid == funcid))
    {
        loopstack_size--;
    }


    ChkLoopStack();
}

