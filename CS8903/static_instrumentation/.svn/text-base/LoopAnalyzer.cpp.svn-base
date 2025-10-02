// Author: Puyan Lotfi <puyan@gatech.edu>

#include <string>
#include <vector>
#include <cstring>
#include <sstream>
#include <stdint.h>
#include <stdlib.h>
#include <iostream>
#include "utility.h"
#include "llvm/Pass.h"
#include "llvm/Value.h"
#include "llvm/Module.h"
#include "LoopAnalyzer.h"
#include "llvm/Function.h"
#include "llvm/LLVMContext.h"
#include "llvm/CallingConv.h"
#include "llvm/Instructions.h"
#include "llvm/DerivedTypes.h"
#include "llvm/Support/Casting.h"
#include "llvm/Analysis/LoopPass.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Analysis/PostDominators.h"

using namespace std;
using namespace llvm;

map<Loop*, uint64_t> s_loopids;
extern map<Function*, uint64_t> s_functionids;

char LoopAnalyzer::ID = 0;
RegisterPass<LoopAnalyzer> RegisterLoopAnalyzer("lipp", "Loop Instrumentation Pass for Prospector");

bool LoopAnalyzer::runOnLoop(Loop* loop, LPPassManager &LPM)
{
    // INFO: This is to avoid infinite recursion
    if (loop->getHeader()->getParent()->getNameStr() == "OnFunctionEntry") return false;
    if (loop->getHeader()->getParent()->getNameStr() == "OnFunctionExit")  return false;
    if (loop->getHeader()->getParent()->getNameStr() == "PrintLoopStack")  return false;
    if (loop->getHeader()->getParent()->getNameStr() == "OnLoopIterate")   return false;
    if (loop->getHeader()->getParent()->getNameStr() == "OnLoopEntry")     return false;
    if (loop->getHeader()->getParent()->getNameStr() == "OnLoopExit")      return false;

    LoopInfo*   loopInfo  = getAnalysisIfAvailable<LoopInfo>();
    uint64_t    loopid    = GetLoopID(loop);

    cerr << "Loop in function: " << loop->getHeader()->getParent()->getNameStr() << "\n";
    cerr << "Loop header basic block: " << loop->getHeader()->getNameStr() << "\n";

    InstrumentLoopEntry   (loopInfo, loop, loopid);
    InstrumentLoopIterate (loopInfo, loop, loopid);
    InstrumentLoopExits   (loopInfo, loop, loopid);

    return true;
}

bool LoopAnalyzer::doInitialization(Loop* L, LPPassManager &LPM)
{
    LPM.initializeAnalysisInfo();
    return true;
}

bool LoopAnalyzer::doFinalization()
{
    return true;
}

void LoopAnalyzer::getAnalysisUsage(AnalysisUsage &AU) const
{
    AU.addRequired<LoopInfo>();
}

uint64_t LoopAnalyzer::GetLoopID(Loop* loop)
{
    if (!loop) return 0;

    if (s_loopids.find(loop) == s_loopids.end())
    {
        uint64_t loopcount = s_loopids.size();
        s_loopids.insert(pair<Loop*, uint64_t>(loop, ++loopcount));
    }

    return s_loopids[loop];
}

string GetLoopMetadata(Loop* loop)
{
    assert(NULL != loop);

    BasicBlock* header = loop->getHeader();
    Function*   parent = header->getParent();

    assert(s_loopids.find(loop)       != s_loopids.end()     && "Invalid loop."    );
    assert(s_functionids.find(parent) != s_functionids.end() && "Invalid function.");

    stringstream sstr; sstr << "( "
    << s_loopids[loop]      << ", "
    << header->getNameStr() << " )\n";

    return sstr.str();
}

///
/// Instrumentation Functions:
///

void LoopAnalyzer::InstrumentLoopEntry(LoopInfo* loopInfo, Loop* loop, uint64_t loopid)
{
    assert(NULL != loopInfo);
    assert(NULL != loop);

    // Insert a preheader if none available.
    FixupLoopEntry(loop);

    // Setup parameters to pass to function call.
    vvector parameters; parameters.push_back(GetStaticLLVMInt64(loopid));

    // Setup function argument types including the return argument.
    vector<const Type*> argumentTypes; argumentTypes.push_back(IntegerType::get(getGlobalContext(), 64));
    FunctionType* returnType = FunctionType::get(Type::getVoidTy(getGlobalContext()), argumentTypes, false);

    InsertFunctionCall("OnLoopEntry", returnType, parameters, loop->getLoopPreheader(), false);
}

void LoopAnalyzer::InstrumentLoopIterate(LoopInfo* loopInfo, Loop* loop, uint64_t loopid)
{
    assert(NULL != loopInfo);
    assert(NULL != loop);
    BasicBlock* header = loop->getHeader();
    BasicBlock* loopBody = NULL;

    for (succ_iterator iter = succ_begin(header);
         iter != succ_end(header);
         ++iter)
    {
        if (loop == loopInfo->getLoopFor(*iter))
        {
            loopBody = *iter; break;
        }
    }

    assert("Loop header does not branch to a proper loop body" && loopBody);

    // Setup parameters to pass to function call.
    vvector parameters; parameters.push_back(GetStaticLLVMInt64(loopid));

    // Setup function argument types including the return argument.
    vector<const Type*> argumentTypes; argumentTypes.push_back(IntegerType::get(getGlobalContext(), 64));
    FunctionType* returnType = FunctionType::get(Type::getVoidTy(getGlobalContext()), argumentTypes, false);

    InsertFunctionCall("OnLoopIterate", returnType, parameters, loopBody, false);
}

void LoopAnalyzer::InstrumentLoopExits(LoopInfo* loopInfo, Loop* loop, uint64_t loopid)
{
    assert(NULL != loopInfo);
    assert(NULL != loop);

    SmallVector<BasicBlock*, 8> exits(0); loop->getExitBlocks(exits);

    for (SmallVectorImpl<BasicBlock*>::iterator iter = exits.begin();
         iter != exits.end();
         ++iter)
    {
        Loop* destLoop = loopInfo->getLoopFor(*iter);
        uint64_t destLoopId = GetLoopID(destLoop);

        // Setup parameters to pass to function call.
        vvector parameters;
        parameters.push_back(GetStaticLLVMInt64(loopid));
        parameters.push_back(GetStaticLLVMInt64(destLoopId));

        // Setup function argument types including the return argument.
        vector<const Type*> argumentTypes;
        argumentTypes.push_back(IntegerType::get(getGlobalContext(), 64)); // loopid
        argumentTypes.push_back(IntegerType::get(getGlobalContext(), 64)); // destination loopid, or 0
        FunctionType* returnType = FunctionType::get(Type::getVoidTy(getGlobalContext()), argumentTypes, false);

        InsertFunctionCall("OnLoopExit", returnType, parameters, *iter, true);
    }
 }

