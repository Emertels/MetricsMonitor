#include "stdafx.h"
#include "TaskbarHelper.h"
#include <algorithm>

// Store monitor info
struct MonitorInfo
{
    HMONITOR hMonitor;
    CRect rect;
};

// Store taskbar info
struct TaskbarInfo
{
    HWND hwnd;
    CRect rect;
};

std::vector<MonitorInfo> monitors;
std::vector<TaskbarInfo> taskbars;

// Callback function for enumerating monitors
static BOOL CALLBACK MonitorEnumProc(HMONITOR hMonitor, HDC hdcMonitor, LPRECT lprcMonitor, LPARAM dwData)
{
    MonitorInfo info;
    info.hMonitor = hMonitor;
    info.rect = *lprcMonitor;
    if (!info.rect.IsRectEmpty())
        monitors.push_back(info);
    else
        ASSERT(FALSE);
    return TRUE;
}

// Callback function for enumerating windows
static BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam)
{
    TCHAR className[256];
    GetClassName(hwnd, className, 256);

    // Check whether this is a secondary monitor's taskbar
    if (_tcscmp(className, _T("Shell_SecondaryTrayWnd")) == 0)
    {
        TaskbarInfo info;
        info.hwnd = hwnd;
        GetWindowRect(hwnd, &info.rect);
        taskbars.push_back(info);
    }

    return TRUE;
}

// Comparator: sort monitors by their top-left corner coordinates
static bool CompareTaskbarByMonitorOrder(const TaskbarInfo& a, const TaskbarInfo& b)
{
    // Iterate over all monitors
    for (const auto& monitor : monitors)
    {
        // Check whether taskbar a is on the current monitor
        bool aInMonitor = (a.rect.left >= monitor.rect.left && a.rect.top >= monitor.rect.top);
        // Check whether taskbar b is on the current monitor
        bool bInMonitor = (b.rect.left >= monitor.rect.left && b.rect.top >= monitor.rect.top);

        // If a is on the current monitor and b is not, a should come before b
        if (aInMonitor && !bInMonitor)
            return true;
        // If b is on the current monitor and a is not, b should come before a
        if (bInMonitor && !aInMonitor)
            return false;
        // If both a and b are on the current monitor, sort by taskbar position
        if (aInMonitor && bInMonitor)
        {
            if (a.rect.left != b.rect.left)
                return a.rect.left < b.rect.left;
            return a.rect.top < b.rect.top;
        }
    }
    // By default, a and b are equal
    return false;
}

void CTaskbarHelper::GetAllSecondaryDisplayTaskbar(std::vector<HWND>& secondary_taskbars)
{
    monitors.clear();
    taskbars.clear();
    secondary_taskbars.clear();

    // Get info for all monitors
    EnumDisplayMonitors(NULL, NULL, MonitorEnumProc, 0);

    // Get all taskbar handles
    EnumWindows(EnumWindowsProc, 0);

    // Sort taskbars by monitor order
    std::sort(taskbars.begin(), taskbars.end(), CompareTaskbarByMonitorOrder);

    //Save taskbar handle
    for (const auto& taskbar : taskbars)
    {
        secondary_taskbars.push_back(taskbar.hwnd);
    }
}

int CTaskbarHelper::GetDisplayNum()
{
    monitors.clear();
    EnumDisplayMonitors(NULL, NULL, MonitorEnumProc, 0);
    return static_cast<int>(monitors.size());
}

int CTaskbarHelper::GetSecondaryTaskbarNum()
{
    taskbars.clear();
    EnumWindows(EnumWindowsProc, 0);
    return static_cast<int>(taskbars.size());
}
