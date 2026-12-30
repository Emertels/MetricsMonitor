#pragma once
#include "PdhQuery.h"

class CPdhDiskUsage : public CPdhQuery
{
public:
    CPdhDiskUsage();
    ~CPdhDiskUsage();

    // Get usage of the specified physical disk (0-100)
    // diskIndex: 0=first physical disk, 1=second...
    // Return value: true=success, false=failure (first call usually fails; retry after 200ms+)
    bool GetDiskUsage(int diskIndex, /*out*/ int& usage);

    // Get list of physical disk names
    const std::vector<CString>& GetDiskNames() const { return m_diskNames; }

    //Find the index of a hard disk by name
    int FindDiskIndex(const std::wstring diskName);

    // Check whether disk monitoring is available
    bool IsAvailable() const { return m_isAvailable; }

private:
    // Extract disk name from counter instance
    void ExtractDiskNames();

    // Handle idle time
    int CalculateUtilization(double idleTime) const;

private:
    bool m_isAvailable{ false };
    std::vector<CString> m_diskNames;  // Disk name list in PDH return order
};