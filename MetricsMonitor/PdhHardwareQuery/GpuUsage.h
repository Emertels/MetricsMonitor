#pragma once
#include "PdhQuery.h"

// GPU usage monitoring class
class CPdhGPUUsage : public CPdhQuery
{
public:
    CPdhGPUUsage();
    ~CPdhGPUUsage();

    // Get GPU usage (0-100)
    // Return value: true=success, false=failure
    // Note: The first call usually returns false (PDH requires warm-up); call again after at least 200ms
    bool GetGpuUsage(/*out*/ int& usage);

};
