#pragma once
#include <Pdh.h>
#include <PdhMsg.h>
#include "PdhQuery.h"

class CPdhCpuFreq : public CPdhQuery
{
public:
    CPdhCpuFreq();

    // Call this function to get CPU frequency.
    // Note: Values are only available starting from the second call; the interval between calls should preferably exceed 200ms
    bool GetCpuFreq(float& freq);

private:
    float max_cpu_freq = 0;
};
