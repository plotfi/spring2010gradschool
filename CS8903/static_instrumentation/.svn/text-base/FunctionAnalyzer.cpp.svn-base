// Author: Puyan Lotfi <puyan@gatech.edu>

#include <map>
#include <string>
#include <sstream>
#include "utility.h"
#include "llvm/LLVMContext.h"
#include "FunctionAnalyzer.h"
#include "llvm/DerivedTypes.h"
#include "llvm/Support/raw_ostream.h"

using namespace std;
using namespace llvm;

map<Function*, uint64_t> s_functionids;

char FunctionAnalyzer::ID = 0;
RegisterPass<FunctionAnalyzer> RegisterFunctionAnalyzer("fipp", "Function Instrumentation Pass for Prospector");

bool FunctionAnalyzer::runOnFunction(Function &F)
{
    // INFO: This is to avoid infinite recursion
    if (F.getNameStr() == "OnFunctionEntry") return false;
    if (F.getNameStr() == "OnFunctionExit")  return false;
    if (F.getNameStr() == "PrintLoopStack")  return false;
    if (F.getNameStr() == "OnLoopIterate")   return false;
    if (F.getNameStr() == "OnLoopEntry")     return false;
    if (F.getNameStr() == "OnLoopExit")      return false;

    uint64_t functionid = GetFunctionID(&F);
    InstrumentFunctionEntry(F, functionid);
    // InstrumentFunctionExit();
    return true;
}

uint64_t FunctionAnalyzer::GetFunctionID(Function* function)
{
    if (!function) return 0;

    if (s_functionids.find(function) == s_functionids.end())
    {
        uint64_t functioncount = s_functionids.size();
        s_functionids.insert(pair<Function*, uint64_t>(function, ++functioncount));
    }

    return s_functionids[function];
}

///
/// Instrumentation Functions:
///

void FunctionAnalyzer::InstrumentFunctionEntry(Function &F, uint64_t functionid)
{
    // Setup parameters to pass to function call.
    vvector parameters; parameters.push_back(GetStaticLLVMInt64(functionid));

    // Setup function argument types including the return argument.
    vector<const Type*> argumentTypes; argumentTypes.push_back(IntegerType::get(getGlobalContext(), 64));
    FunctionType* returnType = FunctionType::get(Type::getVoidTy(getGlobalContext()), argumentTypes, false);

    InsertFunctionCall("OnFunctionEntry", returnType, parameters, &F.getEntryBlock(), true);
}

string GetFunctionMetadata(Function* function)
{
    assert(NULL != function);

    assert(s_functionids.find(function) != s_functionids.end() && "Invalid function id.");

    stringstream sstr;    sstr << "( "
    << s_functionids[function] << ", "
    << function->getNameStr()  << " )\n";

    return sstr.str();
}

