/*
 * Puyan Lotfi
 * CS6241
 * Project 0
 * Professor Santosh Pande
 */

#include "llvm/Pass.h"
#include "llvm/Module.h"
#include "llvm/Function.h"
#include "llvm/ADT/ilist.h"
#include "llvm/BasicBlock.h"
#include "llvm/Instructions.h"
#include "llvm/ADT/Statistic.h"
#include "llvm/Analysis/Trace.h"
#include "llvm/ADT/StringExtras.h"
#include "llvm/CallGraphSCCPass.h"
#include "llvm/Analysis/LoopPass.h"
#include "llvm/Support/raw_ostream.h"

#include <list>
#include <vector>
#include <map>
#include <string>
#include <algorithm>

using namespace std;
using namespace llvm;

static std::list<BasicBlock*> GetAllPredecessors(BasicBlock* basicblock)
{
    std::list<BasicBlock*> preds;

    if (!basicblock) return preds;

    for (pred_iterator iter = pred_begin(basicblock);
         iter != pred_end(basicblock);
         iter++)
    {
        preds.push_back(*iter);
    }

    return preds;
}

namespace
{
    class Project0CallGraphPass : public CallGraphSCCPass
    {
        public:
            static char ID;

            Project0CallGraphPass() : CallGraphSCCPass(&ID),
                callgraph_edgecount(0)
            {
            }

            ~Project0CallGraphPass()
            {
                errs() << "\nTotal Static Call Graph Edge Count:      " << (long long)callgraph_edgecount;
                errs() << "\n";
            }

            virtual bool runOnSCC(const std::vector<CallGraphNode *> &SCC)
            {
                for (unsigned int i = 0; i < SCC.size(); i++)
                {
                    CallGraphNode* currCGNode = SCC[i];

                    if (currCGNode->getFunction())
                        callgraph_edgecount += currCGNode->size();
                }

                return false;
            }

        private:
            double callgraph_edgecount;
    };

    char Project0CallGraphPass::ID = 0;
    RegisterPass<Project0CallGraphPass> RegisterProject0CallGraphPass("project0_callgraph", "Project0 Static CallGraph  Pass");
}

namespace
{
    class Project0FunctionPass : public FunctionPass
    {
        public:

            static char ID;

            Project0FunctionPass() : FunctionPass(&ID),
                function_count(0),
                function_max_bb_count(0),
                function_min_bb_count(0),
                bb_total(0),
                function_max_edge_count(0),
                function_min_edge_count(0),
                edge_total(0),
                total_dominators(0),
                max_dominators(0),
                min_dominators(0),
                unreachable_block_count(0)
            {
            }

            virtual ~Project0FunctionPass()
            {
                errs() << "\nTotal Function Count:                    " << (long long)function_count;
                errs() << "\nTotal Branch Edge Count:                 " << (long long)edge_total;

                errs() << "\n";

                errs() << "\nMax BBs in a Function:                   " << (long long)function_max_bb_count;
                errs() << "\nMin BBs in a Function:                   " << (long long)function_min_bb_count;
                errs() << "\nAverage BBs in a Function:               " << bb_total / function_count;

                errs() << "\n";

                errs() << "\nMax edges in a Function CFG:             " << (long long)function_max_edge_count;
                errs() << "\nMin edges in a Function CFG:             " << (long long)function_min_edge_count;
                errs() << "\nAverage edges in a Function:             " << edge_total / function_count;

                errs() << "\n";

                errs() << "\nMax Dominators Per BasicBlock:           " << (long long)max_dominators;
                errs() << "\nMin Dominators Per BasicBlock:           " << (long long)min_dominators;
                errs() << "\nAverage Dominators Per BasicBlock:       " << total_dominators / bb_total;

                errs() << "\n";

                errs() << "\nMax Dominated Per BasicBlock:            " << (long long)max_dominated;
                errs() << "\nMin Dominated Per BasicBlock:            " << (long long)min_dominated;
                errs() << "\nAverage Dominated Per BasicBlock:        " << total_dominated / bb_total;

                errs() << "\nUnreachable Blocks:                      " << unreachable_block_count;

                errs() << "\n";
            }

            virtual bool runOnFunction(Function &F)
            {
                bool changed = false;

                if (functionsWithStats.find(&F) == functionsWithStats.end())
                {
                    functionsWithStats.insert(pair<Function*, bool>(&F, false));
                }


                DominatorTree* DT = getAnalysisIfAvailable<DominatorTree>();

                if (!functionsWithStats[&F])
                {
                    ++function_count;

                    double bb_count = 0;
                    double edge_count = 0;

                    for (iplist<BasicBlock>::iterator iter = F.getBasicBlockList().begin();
                            iter != F.getBasicBlockList().end();
                            iter++)
                    {
                        ++bb_count;

                        BasicBlock* currBB = iter;
                        double total_dominators_of_currBB = 0;
                        double total_dominated_by_currBB = 0;

                        for (Function::iterator iter = F.getBasicBlockList().begin();
                                iter != F.getBasicBlockList().end();
                                ++iter)
                        {
                            total_dominators_of_currBB += DT->dominates(iter, currBB);
                            total_dominated_by_currBB += DT->dominates(currBB, iter);
                        }

                        max_dominators = max(total_dominators_of_currBB, max_dominators);
                        min_dominators = min(total_dominators_of_currBB, min_dominators ? min_dominators : total_dominators_of_currBB);
                        total_dominators += total_dominators_of_currBB;

                        max_dominated = max(total_dominated_by_currBB, max_dominators);
                        min_dominated = min(total_dominated_by_currBB, min_dominators ? min_dominators : total_dominated_by_currBB);
                        total_dominated += total_dominated_by_currBB;

                        if (currBB->getTerminator()->getOpcode() == 2)
                            edge_count += cast<BranchInst>(currBB->getTerminator())->getNumSuccessors();
                    }

                    function_max_bb_count = max(bb_count, function_max_bb_count);
                    function_min_bb_count = min(bb_count, function_min_bb_count ? function_min_bb_count : bb_count);
                    bb_total += bb_count;

                    function_max_edge_count = max(edge_count, function_max_edge_count);
                    function_min_edge_count = min(edge_count, function_min_edge_count ? function_min_edge_count : edge_count);
                    edge_total += edge_count;

                    functionsWithStats[&F] = true;
                }

                list<BasicBlock *> toRemove;

                 for (iplist<BasicBlock>::iterator iter = F.getBasicBlockList().begin();
                      iter != F.getBasicBlockList().end();
                      iter++)
                {
                    BasicBlock* entryBB = &F.getEntryBlock();
                    BasicBlock* currBB = iter;
                    list<BasicBlock*> preds = GetAllPredecessors(currBB);

                    if (!DT->dominates(entryBB, currBB))
                    {
                        toRemove.push_back(currBB);
                    }
                }

                for (list<BasicBlock *>::iterator iter = toRemove.begin();
                     iter != toRemove.end();
                     iter++)
                {
                    changed = true;
                    ++unreachable_block_count;
                    (*iter)->eraseFromParent();
                }

                return changed;
            }


            virtual void getAnalysisUsage(AnalysisUsage &AU) const
            {
                AU.addRequired<DominatorTree>();
            }

        private:

            std::map<Function*, bool> functionsWithStats;

            double function_count;
            double function_max_bb_count;
            double function_min_bb_count;
            double bb_total;

            double function_max_edge_count;
            double function_min_edge_count;
            double edge_total;

            double total_dominators;
            double max_dominators;
            double min_dominators;

            double total_dominated;
            double max_dominated;
            double min_dominated;

            int unreachable_block_count;
    };

    char Project0FunctionPass::ID = 0;
    RegisterPass<Project0FunctionPass> RegisterProject0FunctionPass("project0", "Project0 Function and Dominator Pass");
}

namespace
{
    class Project0LoopPass : public LoopPass
    {
        public:

            static char ID;

            Project0LoopPass() : LoopPass(&ID),
                total_loop_basicblocks(0),
                max_loop_basicblock_per_function(0),
                min_loop_basicblocks_per_function(0),
                loop_count(0),
                function_count(0)
            {
            }

            virtual ~Project0LoopPass()
            {
                double max_loop_count_per_function = 0;
                double min_loop_count_per_function = 0;

                for (map<Function*,double>::iterator iter = function_loop_count.begin();
                     iter != function_loop_count.end();
                     iter++)
                {
                    max_loop_count_per_function = max(loop_count, max_loop_count_per_function);
                    min_loop_count_per_function = min(iter->second,
                            min_loop_count_per_function ? min_loop_count_per_function : iter->second);
                }

                errs() << "\nTotal Loop Count:                        " << (long long)loop_count;

                errs() << "\n";

                errs() << "\nMax Loops in a Function:                 " << (long long)max_loop_count_per_function;
                errs() << "\nMin Loops in a Function:                 " << (long long)min_loop_count_per_function;
                errs() << "\nAverage Loops in a Function:             " << loop_count / function_count;

                errs() << "\n";

                errs() << "\nMax Loop BBs in a Function:              " << (long long)max_loop_basicblock_per_function;
                errs() << "\nMin Loop BBs in a Function:              " << (long long)min_loop_basicblocks_per_function;
                errs() << "\nAverage Loops BBs in a Function:         " << total_loop_basicblocks / function_count;

                errs() << "\n";
            }

            virtual bool runOnLoop(Loop* L, LPPassManager &LPM)
            {
                Function* function = L->getHeader()->getParent();

                ++loop_count;
                function_count = max(function_count, (double)function->getParent()->getFunctionList().size());

                if (function_loop_count.find(function) == function_loop_count.end())
                {
                    function_loop_count.insert(pair<Function*, double>(function, 0));
                }

                function_loop_count[function]++;

                double loop_basicblock_count = L->getBlocks().size();

                max_loop_basicblock_per_function = max(loop_basicblock_count, max_loop_basicblock_per_function);
                min_loop_basicblocks_per_function = min(loop_basicblock_count,
                        min_loop_basicblocks_per_function ? min_loop_basicblocks_per_function : loop_basicblock_count);
                total_loop_basicblocks += loop_basicblock_count;


                return false;
            }

            virtual void getAnalysisUsage(AnalysisUsage &AU) const
            {
                AU.addRequired<DominatorTree>();
            }

        private:
            map<Function*, double> function_loop_count;
            double total_loop_basicblocks;
            double max_loop_basicblock_per_function;
            double min_loop_basicblocks_per_function;
            double loop_count;
            double function_count;
    };

    char Project0LoopPass::ID = 0;
    RegisterPass<Project0LoopPass> RegisterProject0LoopPass("project0_loop", "Project0 Loop Pass");
}

