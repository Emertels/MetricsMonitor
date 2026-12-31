#pragma once
#include "MainWndSettingsDlg.h"
#include "TaskBarSettingsDlg.h"
#include "GeneralSettingsDlg.h"
#include "afxcmn.h"
#include "CTabCtrlEx.h"
#include "BaseDialog.h"
#include "LinkStatic.h"

// Embedded About tab inside Options dialog (no .rc modification required)
class CAboutTabDlg : public CTabDlg
{
    DECLARE_DYNAMIC(CAboutTabDlg)
public:
    explicit CAboutTabDlg(CWnd* pParent = nullptr);
    virtual ~CAboutTabDlg() = default;

    BOOL CreateTab(CWnd* pParent);
    virtual void RefreshLanguage() override;
    int GetDesiredHeight(int width) const;

protected:
    CStatic m_version_static;
    CStatic m_compile_static;
    CStatic m_curator_static;
    CStatic m_third_party_header;
    CStatic m_links_header;
    CStatic m_tips_header;
    CStatic m_tips_body;
    CLinkStatic m_lhm_link;
    CLinkStatic m_tinyxml2_link;
    CLinkStatic m_github_link;
    CLinkStatic m_license_link;
    CToolTipCtrl m_tool_tip;
    CFont m_font_normal;
    CFont m_font_bold;
    CRect m_pill_rects[4]{};
    int m_hover_pill{ -1 };
    int m_div_y[2]{};
    int m_tips_div_y{ 0 };
    int m_total_content_h{ 420 };

    virtual CString GetDialogName() const override;
    virtual void PostResizeLayout() override;
    void LayoutControls(int cx, int cy);
    void UpdateTexts();
    CRect CalcBannerRect(int cx) const;
    int HitTestPill(CPoint pt) const;

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog() override;
    virtual BOOL PreTranslateMessage(MSG* pMsg) override;
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnPaint();
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnMouseLeave();
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
    afx_msg LRESULT OnLinkClicked(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnOpenLicenseDlg(WPARAM wParam, LPARAM lParam);
};

// COptionsDlg dialog

#define OPTION_DLG_NAME _T("OptionsDlg")
#define WM_REFRESH_LANG_LIVE (WM_USER + 1099)
#define WM_OPEN_LICENSE_DLG  (WM_USER + 1100)

class COptionsDlg : public CBaseDialog
{
    DECLARE_DYNAMIC(COptionsDlg)

public:
    COptionsDlg(int tab = 0, CWnd* pParent = NULL);   // Standard constructor
    virtual ~COptionsDlg();

    // Dialog data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_OPTIONS_DIALOG };
#endif

    CMainWndSettingsDlg m_tab1_dlg{ this };
    CTaskBarSettingsDlg m_tab2_dlg{ this };
    CGeneralSettingsDlg m_tab3_dlg{ this };
    CAboutTabDlg m_tab4_dlg{ this };

    void RefreshAllLanguages();
    void AutoSaveIfChanged(bool force_apply = false);
    void DisableAutoSaveForReset();
    void SnapshotSavedData();

protected:
    CTabCtrlEx m_tab;
    CStatic m_auto_save_status;
    int m_tab_selected;
    std::vector<CTabDlg*> m_tab_vect;
    std::vector<int> m_tab_height;

    MainWndSettingData m_last_main_data;
    TaskBarSettingData m_last_taskbar_data;
    GeneralSettingData m_last_general_data;
    bool m_auto_save_ready{ false };
    bool m_in_auto_save{ false };

    void PositionFooterControls(int cx, int cy);
    void EnsureAdequateWindowSize(bool force_expand_to_min = true);
    void UpdateTabLayout(size_t index);
    void AutoFitAboutTabHeight(bool entering_about);
    bool HasSettingsChanged() const;
    bool m_tab_dirty[4]{};
    int m_pre_about_wnd_h{ 0 };
    bool m_about_auto_expanded{ false };

    virtual CString GetDialogName() const override;
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    virtual BOOL PreTranslateMessage(MSG* pMsg) override;
    virtual void OnOK();
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnExitSizeMove();
    virtual void OnCancel();
    afx_msg void OnClose();
    afx_msg void OnBnClickedApplyButton();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnDestroy();
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg LRESULT OnRefreshLangLive(WPARAM wParam, LPARAM lParam);
};
