#pragma once
#include <vector>
class CTaskbarHelper
{
public:
    //Get taskbars on all secondary monitors, ordered by monitor
    static void GetAllSecondaryDisplayTaskbar(std::vector<HWND>& secondary_taskbars);

    //Get monitor count
    static int GetDisplayNum();

    //Get number of secondary monitor taskbars
    static int GetSecondaryTaskbarNum();
};

