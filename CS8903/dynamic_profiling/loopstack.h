#ifndef _LOOPSTACK_H_
#define _LOOPSTACK_H_

#include <stdint.h>

typedef struct loopNode
{
    struct loopNode* next;
    char* basicblock;
    uint64_t loopid;
    uint64_t funcid;
    char* loopName;
    char* parentLoopName;
    char* functionName;
    /* Be sure to add an entry in new and init */
} LoopNode;

LoopNode* newLoopNode();
void initLoopNode(LoopNode** loop, char* basicblock, uint64_t loopid, uint64_t funcid, char* loopName, char* parentLoopName, char* functionName);
void PrintLoopStack();
void PushLoopStack(uint64_t loopid, uint64_t funcid, char* loopName, char* parentLoopName, char* functionName);
void PopLoopStack(uint64_t loopid, uint64_t funcid, char* loopName, char* parentLoopName, char* functionName);

#define IMPLICIT_EMPTY_LOOP_STACK_PRINTOUT 1

#define ChkLoopStack() \
    do { \
        if (loopstack_size < 0 || loopstack_size > 6000) { \
            printf("LOOPSTACK INCONSISTENCY at %s:%d loopstack_size(%d)\n", __FILE__, __LINE__, loopstack_size); \
            PrintLoopStack(); \
            exit(0); \
        } \
    } while (0)


#endif // _LOOPSTACK_H_

