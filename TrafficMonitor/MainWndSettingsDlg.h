#pragma once
#include "ColorStatic.h"
#include "afxwin.h"
#include "SpinEdit.h"
#include "TabDlg.h"
#include "MainWndColorDlg.h"
#include "ComboBox2.h"

// CMainWndSettingsDlg dialog

class CMainWndSettingsDlg : public CTabDlg
{
    DECLARE_DYNAMIC(CMainWndSettingsDlg)

public:
    CMainWndSettingsDlg(CWnd* pParent = NULL);   // Standard constructor
    virtual ~CMainWndSettingsDlg();

    //Option settings data
    MainWndSettingData m_data;

    bool m_text_disable{ false };   //If true, disallow setting "display text" and disallow swapping upload and download positions
    void RefreshComboTexts();
    void SyncFromControlsSilent();
    void SyncSkinSettings(const SkinSettingData& data);
    void ApplyMainWndColorsLive(const std::map<CommonDisplayItem, COLORREF>& colors);

// Dialog data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_MAIN_WND_SETTINGS_DIALOG };
#endif


protected:
    //Control variable
    CColorStatic m_color_static;
    CToolTipCtrl m_toolTip;
    CComboBox2 m_unit_combo;
    CButton m_hide_unit_chk;
    CSpinEdit m_font_size_edit;
    CComboBox2 m_double_click_combo;
    CComboBox2 m_memory_display_combo;

    // Quick-access "Other Functions" section matching the tray menu (+ Close action & Factory Reset)
    CButton m_other_funcs_group;
    CButton m_quick_skin_btn;
    CButton m_quick_icon_btn;
    CButton m_quick_history_btn;
    CButton m_quick_plugins_btn;
    CStatic m_close_action_icon;
    CStatic m_close_action_label;
    CComboBox2 m_close_action_combo;
    CButton m_reset_factory_btn;
    CButton m_backup_btn;

protected:
    void DrawStaticColor();
    void IniUnitCombo();
    void EnableControl();
    void CreateOtherFunctionsSection();
    void UpdateOtherFunctionsTexts();
    void LayoutOtherFunctionsSection();

    virtual void SetControlMouseWheelEnable(bool enable) override;
    virtual bool InitializeControls() override;
    virtual void PostResizeLayout() override;
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    //afx_msg void OnEnChangeUploadEdit();
    //afx_msg void OnEnChangeDownloadEdit();
    //afx_msg void OnEnChangeCpuEdit();
    //afx_msg void OnEnChangeMemoryEdit();
    //afx_msg void OnBnClickedSetDefaultButton();
    afx_msg void OnBnClickedSetFontButton();
    afx_msg void OnBnClickedSwitchUpDownCheck();
    afx_msg void OnBnClickedFullscreenHideCheck();
    afx_msg void OnBnClickedSpeedShortModeCheck2();
    afx_msg void OnCbnSelchangeUnitCombo();
    afx_msg void OnBnClickedHideUnitCheck();
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    virtual void OnOK();
    afx_msg void OnBnClickedHidePercentageCheck();
protected:
    afx_msg LRESULT OnStaticClicked(WPARAM wParam, LPARAM lParam);
public:
    afx_msg void OnBnClickedSpecifyEachItemColorCheck();
    afx_msg void OnCbnSelchangeDoubleClickCombo();
    afx_msg void OnBnClickedSeparateValueUnitCheck();
    afx_msg void OnBnClickedUnitByteRadio();
    afx_msg void OnBnClickedUnitBitRadio();
    afx_msg void OnBnClickedShowToolTipChk();
    afx_msg void OnBnClickedBrowseButton();
    afx_msg void OnBnClickedDisplayTextSettingButton();
    afx_msg void OnCbnSelchangeMemoryDisplayCombo();
    afx_msg void OnBnClickedAlwaysOnTopCheck();
    afx_msg void OnBnClickedMousePenetrateCheck();
    afx_msg void OnBnClickedLockWindowPosCheck();
    afx_msg void OnBnClickedAlowOutOfBorderCheck();
    afx_msg void OnBnClickedResotreSkinDefaultButton();
    afx_msg void OnEnChangeFontSizeEdit();
    afx_msg void OnBnClickedQuickSkin();
    afx_msg void OnBnClickedQuickIcon();
    afx_msg void OnBnClickedQuickHistory();
    afx_msg void OnBnClickedQuickPlugins();
    afx_msg void OnCbnSelchangeMainCloseAction();
    afx_msg void OnBnClickedMainResetFactory();
    afx_msg void OnBnClickedMainBackup();
};
