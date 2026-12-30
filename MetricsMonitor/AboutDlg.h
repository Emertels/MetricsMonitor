#pragma once
#include "LinkStatic.h"
#include "BaseDialog.h"

// CAboutDlg dialog used for the application's About menu item

class CAboutDlg : public CBaseDialog
{
public:
    CAboutDlg();

    // Dialog data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_ABOUTBOX };
#endif

protected:
    CLinkStatic m_acknowledgement;
    CLinkStatic m_github;
    CLinkStatic m_license;
    CToolTipCtrl m_tool_tip;
    CLinkStatic m_translator_static;
    CLinkStatic m_openhardwaremonitor_link;
    CLinkStatic m_tinyxml2_link;

    CBitmap m_about_pic;
    CRect m_pill_rects[4]{};
    int m_hover_pill{ -1 };
    int m_div1_y{ 0 };
    int m_div2_y{ 0 };
    void LayoutExtraFooter();
    int HitTestPill(CPoint pt) const;

    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    CString GetDonateList();        //Load donor list from resources
    virtual CString GetDialogName() const override;
    virtual bool InitializeControls() override;
    CRect CalculatePicRect();       //Calculate image position

    // Implementation
protected:
    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    //  afx_msg void OnStnClickedStaticDonate();
protected:
    afx_msg LRESULT OnLinkClicked(WPARAM wParam, LPARAM lParam);
public:
    afx_msg void OnPaint();
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnMouseLeave();
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
};
