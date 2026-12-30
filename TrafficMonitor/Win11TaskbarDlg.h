#pragma once
#include "TaskBarDlg.h"
class CWin11TaskbarDlg :
    public CTaskBarDlg
{
public:

private:
    // Inherited via CTaskBarDlg
    void InitTaskbarWnd() override;
    virtual void AdjustTaskbarWndPos(bool force_adjust) override;
    void ResetTaskbarPos() override;
    virtual HWND GetParentHwnd() override;

    HWND m_hNotify;     //Handle to the taskbar notification area
    HWND m_hStart;      //Handle of the Start button
    CRect m_rcNotify;   //Bounding rectangle of the taskbar notification area
    CRect m_rcStart;     //Bounding rectangle of the Start button
    int m_last_notify_width{};
    int m_last_start_pos{};

    // Inherited via CTaskBarDlg
    void CheckTaskbarOnTopOrBottom() override;

};

