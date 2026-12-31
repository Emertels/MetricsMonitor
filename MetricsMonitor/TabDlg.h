//Child dialog class used inside a Tab control
#pragma once
#include "BaseDialog.h"

class CTabDlg : public CBaseDialog
{
    DECLARE_DYNAMIC(CTabDlg)
public:
    CTabDlg(UINT nIDTemplate, CWnd *pParent = NULL);
    ~CTabDlg();
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    virtual BOOL OnInitDialog();
    CWnd* GetParentWindow();
    void SetScrollbarInfo(int nPage, int nMax);
    virtual void OnTabEntered() {}      //Called when the tab switches to this window
    virtual void OnOK();
    void SetScrollEnable(bool enable) { m_scroll_enable = enable; }
    virtual void SetControlMouseWheelEnable(bool enable) {}     //Override this function in derived classes to control whether the control responds to mouse wheel events
    virtual void OnSettingsApplied() {}   //Called after settings are applied when the "Apply" button is clicked

    bool IsScrollBarVisible();    //Whether scrollbar is visible
    virtual void RefreshLanguage() override;

private:
    void ScrollWindowSimple(int step, bool absolute = false);
    void SyncThinScrollBar(bool force_visible = false);

protected:
    void EnableDlgCtrl(UINT id, bool enable);
    void ShowDlgCtrl(UINT id, bool show);

protected:
    CWnd* m_pParent;
    bool m_scroll_enable{ false };
    int m_last_pos{};
    int m_last_page{};
    int m_last_max{};
    int m_wheel_accum{};
    HWND m_thin_vscroll{ nullptr };
    RECT m_thin_last_rect{};
    bool m_thin_last_vis{ false };

protected:
    // Virtual method of CWnd, declared in afxwin.h, implemented in wincore.cpp, called by CWnd when handling WM_SIZE
    // Internally performs some checks and then calls m_pDynamicLayout->Adjust() using CWnd's CMFCDynamicLayout pointer
    virtual void ResizeDynamicLayout() override final;  // Overridden here to change call timing from before default window OnSize to after parent window OnSize
    virtual void PostResizeLayout() {}                  // Runs right after ResizeDynamicLayout at scroll=0 so modular widths never get overwritten

public:
    DECLARE_MESSAGE_MAP()
    afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
    afx_msg void OnDestroy();
};

