#include "statistics.h"

static ProgramStatistic programStats;

extern "C" double GetTimeSinceEpoch_AsDouble()
{
    struct timeval tv;
    struct timezone tz;
    tz.tz_minuteswest = 0;
    tz.tz_dsttime = 0;

    gettimeofday(&tv, &tz);

    //printf("LoopTime: %ld %ld\n", tv.tv_sec, tv.tv_usec);

    return (((double)tv.tv_sec) + (((double)tv.tv_usec) / 1000000.0F));
}

/*
extern "C" void __attribute__((always_inline)) ProvideFunctionStats(uint64_t functionid, char* functionName)
{
    if (!functionName || string(functionName) == "") return;

    if (programStats.m_functionids.find(functionName) != programStats.m_functionids.end())
    {
        FunctionStatistic* functionStat = programStats.m_functions[programStats.m_functionids[functionName]];
        functionStat->m_callCount++;
    }
    else
    {
        FunctionStatistic* functionStat = new FunctionStatistic(++programStats.m_functionCount, functionName);
        functionStat->m_callCount++;
        programStats.m_functionids.insert(pair<string, int>(functionStat->m_name, functionStat->m_id));
        programStats.m_functions.insert(pair<int, FunctionStatistic*>(functionStat->m_id, functionStat));
    }
}
*/

extern "C" void ProvideLoopStats(uint64_t loopid, char* loopName, char* parentLoopName, char* functionName, unsigned direction)
{

    /*
    if (programStats.m_functionids.find(functionName) == programStats.m_functionids.end())
    {
        string msg = "";

        for (map<int, FunctionStatistic*>::iterator func_iter = programStats.m_functions.begin();
             func_iter != programStats.m_functions.end();
             func_iter++)
        {
            msg += func_iter->second->m_name + "\n";
        }

        msg = string("Function ") + functionName + " not found from the following selection: \n" + msg;

        error(msg.c_str());
    }
    */

    // int functionId = programStats.m_functionids[functionName];
    // FunctionStatistic* functionStat = programStats.m_functions[functionId];

    LoopStatistic* loopStat = NULL;

    //if (programStats.m_loops.find(loopid) != programStats.m_loops.end())
    if (programStats.m_loops[loopid] != NULL)
    {
        //printf("found %lld\n", loopid);
        loopStat = programStats.m_loops[loopid];
    }
    else
    {
        // Use this for debugging memory allocation bugs / leaks.
        //printf("newing %lld\n", loopid);
        loopStat = new LoopStatistic(++programStats.m_loopCount, loopName, parentLoopName, functionName);
        //programStats.m_loops.insert(pair<int, LoopStatistic*>(loopStat->m_id, loopStat));
        programStats.m_loops[loopid] = loopStat;
    }

    switch (direction)
    {
        case LOOPENTRY:
        {
            loopStat->m_isNaturalLoop = true;
            loopStat->m_entryCount++;

            if (!loopStat->m_duration)
            {
                loopStat->m_entryTime = loopStat->m_entryTime ?
                                        loopStat->m_entryTime :
                                        GetTimeSinceEpoch_AsDouble();
            }

            break;
        }
        case LOOPITERATE:
        {
            loopStat->m_tripCount++;

            if (!loopStat->m_duration)
            {
                loopStat->m_entryTime = loopStat->m_entryTime ?
                                        loopStat->m_entryTime :
                                        GetTimeSinceEpoch_AsDouble();
            }

            break;
        }
        case LOOPEXIT:
        {
            loopStat->m_hasNormalExit = true;
            loopStat->m_exitCount++;

            if (loopStat->m_entryTime && !loopStat->m_duration)
            {
                loopStat->m_exitTime      = GetTimeSinceEpoch_AsDouble();
                loopStat->m_duration     += (loopStat->m_exitTime - loopStat->m_entryTime);
                //loopStat->m_entryTime     = 0;
                //loopStat->m_exitTime      = 0;
            }

            break;
        }
        default:
            assert(false && "Provided loop statistic must be either for a loop entry, iterate, or exit.");
    }
}

