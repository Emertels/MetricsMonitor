#pragma once
#include "TaskBarDlg.h"
class CClassicalTaskbarDlg :
    public CTaskBarDlg
{
public:

private:
    // Inherited via CTaskBarDlg
    virtual void AdjustTaskbarWndPos(bool force_adjust) override;
    void InitTaskbarWnd() override;
    void ResetTaskbarPos() override;
    virtual HWND GetParentHwnd() override;

private:
    CRect m_rcMinOri;   //Bounding rectangle of the minimized window in initial state
    int m_left_space{};			//Left margin between the minimized window and the secondary window
    int m_top_space{};			//Top margin between the minimized window and the secondary window (when the taskbar is on the left or right side of the screen)
    HWND m_hBar{};      //Handle to the secondary container of the taskbar window
    HWND m_hMin{};      //Handle of the minimized window
    CRect m_rcBar;      //Bounding rectangle of the taskbar window in initial state
    CRect m_rcMin;      //Bounding rectangle of the minimized window

    int m_last_width{};     //Previous width used to detect width changes
    int m_last_height{};    //Previous height used to detect height changes (when the taskbar is on the left or right side of the screen)
    int m_right_reserve{};  //Reserved width occupied by any pre-existing band to the right of MSTaskSwWClass

    // Inherited via CTaskBarDlg
    void CheckTaskbarOnTopOrBottom() override;
};

