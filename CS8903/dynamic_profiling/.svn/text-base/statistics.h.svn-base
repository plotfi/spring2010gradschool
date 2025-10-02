#ifndef _STATISTICS_H_
#define _STATISTICS_H_

#include <stdio.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/time.h>

#define LOOPEXIT    2
#define LOOPENTRY   0
#define LOOPITERATE 1

#ifndef __cplusplus
extern int loopstack_size;
extern int max_loopstack_size;

/* void   ProvideFunctionStats (uint64_t fid); */
void   ProvideLoopStats(uint64_t loopid, char* loopName, char* parentLoopName, char* functionName, unsigned direction);
double GetTimeSinceEpoch_AsDouble();

#else

extern "C" int loopstack_size;
extern "C" int max_loopstack_size;

/* extern "C" void   ProvideFunctionStats(uint64_t fid); */
extern "C" void   ProvideLoopStats(uint64_t loopid, char* loopName, char* parentLoopName, char* functionName, unsigned direction);
extern "C" double GetTimeSinceEpoch_AsDouble();

#include <map>
#include <list>
#include <string>
#include <cassert>
#include <fstream>
#include <iostream>

using namespace std;

struct BasicBlockStatistic
{
    string name;
    string parent;
};

struct LoopStatistic
{
    LoopStatistic(int id = 0, string name = "", string parentLoop = "", string parentFunction = "") :
        m_id(id),
        m_parentLoop_id(0),
        m_parentFunction_id(0),
        m_parentBasicblock_id(0),
        m_entryCount(0),
        m_tripCount(0),
        m_exitCount(0),
        m_weight(0),
        m_duration(0),
        m_entryTime(0),
        m_exitTime(0),
        m_isNaturalLoop(false),
        m_hasNormalExit(false),
        m_staticAnalysis(false),
        m_name(name),
        m_parentLoop(parentLoop),
        m_parentFunction(parentFunction),
        m_parentBasicblock("")
    {
    }

    virtual ~LoopStatistic()
    {
    }


    int    m_id;
    int    m_parentLoop_id;
    int    m_parentFunction_id;
    int    m_parentBasicblock_id;
    int    m_entryCount;
    int    m_tripCount;
    int    m_exitCount;
    int    m_weight;
    double m_duration;
    double m_entryTime;
    double m_exitTime;
    bool   m_isNaturalLoop;
    bool   m_hasNormalExit;
    bool   m_staticAnalysis;
    string m_name;
    string m_parentLoop;
    string m_parentFunction;
    string m_parentBasicblock;
    // ipdom
};


/*
   struct FunctionStatistic
   {
   FunctionStatistic(int id = 0, string name = "") :
   m_id(id),
   m_name(name),
   m_loopCount(0),
   m_basicblockCount(0),
   m_callCount(0)
   {
   }

   virtual ~FunctionStatistic()
   {
   }

   int m_id;
   string m_name;
   int m_loopCount; // loop count is used to get the next loop id
   int m_basicblockCount;
   int m_callCount;
   map<int, LoopStatistic*> m_loops;
   map<string, int> m_loopids;
   };
   */

struct ProgramStatistic
{
    ProgramStatistic() :
        m_loopCount(0)
    {
        for (int i = 0; i < 200; i++)
        {
            m_loops[i] = NULL;
        }
    }

    virtual ~ProgramStatistic()
    {
        // ofstream function_outfile("functionstats.csv");
        ofstream loop_outfile("loopstats.csv");

        // if (!function_outfile || !loop_outfile)
        assert(loop_outfile && "Stats files could not be opened.");

        loop_outfile.precision(12);

        // put end of program printouts here

        /*
           function_outfile << "Function Name, Call Count" << endl;

           for (map<int, FunctionStatistic*>::iterator func_iter = m_functions.begin();
           func_iter != m_functions.end();
           func_iter++)
           {
           function_outfile << func_iter->second->m_name << ", "
           << func_iter->second->m_callCount
           <<endl;
           }
           */

        loop_outfile << "Loop Name, Parent Loop Name, Parent Function, Trip Count, Total Duration, Is Natural Loop, Has Normal Exit" << endl;

        //for (map<int, LoopStatistic*>::iterator loop_iter = m_loops.begin();
        //    loop_iter != m_loops.end();
        //    loop_iter++)

        cout << "Printing Result\n";



        map<uint64_t, LoopStatistic*> sorted_by_hotness;


        for (int i = 0; i < m_loopCount; i++)
        {
            LoopStatistic* loopstat = m_loops[i];

            if (!m_loops[i]) continue;

            sorted_by_hotness.insert(pair<uint64_t, LoopStatistic*>(m_loops[i]->m_tripCount, m_loops[i]));
        }

        for (map<uint64_t, LoopStatistic*>::reverse_iterator iter = sorted_by_hotness.rbegin();
                iter != sorted_by_hotness.rend();
                iter++)
        {
            LoopStatistic* loopstat = iter->second;

            loop_outfile << loopstat->m_name            << ", "
                << loopstat->m_parentLoop      << ", "
                << loopstat->m_parentFunction  << ", "
                << loopstat->m_tripCount       << ", "
                << loopstat->m_duration        << ", "
                << (loopstat->m_isNaturalLoop ? "yes" : "no")   << ", "
                << (loopstat->m_hasNormalExit   ? "yes" : "no")
                // << loop_iter->second->m_entryTime       << ", "
                // << loop_iter->second->m_exitTime
                << endl;
        }

        /*
           loop_outfile << loopstat->m_name            << ", "
           << loopstat->m_parentLoop      << ", "
           << loopstat->m_parentFunction  << ", "
           << loopstat->m_tripCount       << ", "
           << loopstat->m_duration        << ", "
           << (loopstat->m_isNaturalLoop ? "yes" : "no")   << ", "
           << (loopstat->m_hasNormalExit   ? "yes" : "no")
        // << loop_iter->second->m_entryTime       << ", "
        // << loop_iter->second->m_exitTime
        << endl;
        */


        // function_outfile.close();
        loop_outfile.close();


        cout << "Loop Count: " << m_loopCount << endl;
        cout << "Final Loop Stack Count: " << loopstack_size << endl;
        cout << "Max Loop Stack Count: " << max_loopstack_size << endl;

    }

    // int m_functionCount; // function count is the next function id
    // map<int, FunctionStatistic*> m_functions;

    int m_loopCount; // function count is the next function id
    //map<int, LoopStatistic*> m_loops;

    LoopStatistic* m_loops[200];

};

#endif

#endif // _STATISTICS_H_

