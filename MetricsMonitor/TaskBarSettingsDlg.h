#pragma once
#include "ColorStatic.h"
#include "afxwin.h"
#include "SpinEdit.h"
#include "TabDlg.h"
#include "TaskbarColorDlg.h"
#include "ComboBox2.h"

// CTaskBarSettingsDlg dialog

class CTaskBarSettingsDlg : public CTabDlg
{
    DECLARE_DYNAMIC(CTaskBarSettingsDlg)

public:
    CTaskBarSettingsDlg(CWnd* pParent = NULL);   // Standard constructor
    virtual ~CTaskBarSettingsDlg();

    bool IsStyleModified();

    //When auto-adaptation to Windows 10 dark/light mode is enabled, save the current config to the corresponding preset
    void SaveColorSettingToDefaultStyle();
    void RefreshComboTexts();
    void SyncFromControlsSilent();
    void SyncTooltipOpacityLive();
    void ApplyTaskbarColorsLive(const std::map<CommonDisplayItem, TaskbarItemColor>& colors);

    //Option settings data
    TaskBarSettingData m_data;

	CWinVersionHelper m_win_version;        //Current Windows version

    // Dialog data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_TASKBAR_SETTINGS_DIALOG };
#endif

protected:
    //Control variable
    CColorStatic m_text_color_static;
    CColorStatic m_back_color_static;
    CColorStatic m_trans_color_static;
    CColorStatic m_status_bar_color_static;
    CToolTipCtrl m_toolTip;
    CComboBox2 m_unit_combo;
    CButton m_hide_unit_chk;
    CSpinEdit m_font_size_edit;
    CComboBox2 m_double_click_combo;
    CComboBox2 m_digit_number_combo;
    CMenu m_default_style_menu;
    CMenu m_modify_default_style_menu;
    CButton m_background_transparent_chk;
    CComboBox2 m_memory_display_combo;
    CSpinEdit m_item_space_edit;
    CSpinEdit m_vertical_margin_edit;
    CSpinEdit m_net_speed_figure_max_val_edit;
    CComboBox2 m_net_speed_figure_max_val_unit_combo;
    CComboBox2 m_displays_combo;
    CStatic m_lbl_tb_tip_opacity;
    CSliderCtrl m_slider_tb_tip_opacity;
    CStatic m_lbl_tb_tip_opacity_val;
    CStatic m_sep_tb_bg_opacity;
    CStatic m_lbl_tb_bg_opacity;
    CSliderCtrl m_slider_tb_bg_opacity;
    CStatic m_lbl_tb_bg_opacity_val;
    bool m_updating_tb_tip_opacity{ false };
    HWND m_grp_taskbar{ nullptr };
    HWND m_grp_color{ nullptr };
    HWND m_grp_display{ nullptr };
    HWND m_grp_unit{ nullptr };
    HWND m_grp_graph{ nullptr };
    HWND m_grp_render{ nullptr };
    HWND m_lbl_netspeed_unit{ nullptr };
    HWND m_lbl_unit_selection{ nullptr };
    HWND m_lbl_render_note{ nullptr };
    int m_desired_height{ 0 };

    bool m_style_modified{};

protected:
    void CaptureStaticGroupHandles();
    void DrawStaticColor();
    void IniUnitCombo();

    void ApplyDefaultStyle(int index);      //Apply a preset scheme

public:
    void ModifyDefaultStyle(int index);     //Save current color settings to a preset scheme
    int GetDesiredHeight() const;

protected:
    void EnableControl();
    virtual void SetControlMouseWheelEnable(bool enable) override;
    virtual bool InitializeControls() override;
    virtual void PostResizeLayout() override;

    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    afx_msg void OnBnClickedSetFontButton1();
    afx_msg void OnBnClickedTaskbarWndOnLeftCheck();
    afx_msg void OnBnClickedSpeedShortModeCheck();
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    afx_msg void OnCbnSelchangeUnitCombo();
    afx_msg void OnBnClickedHideUnitCheck();
    virtual void OnOK();
    afx_msg void OnBnClickedValueRightAlignCheck();
    afx_msg void OnBnClickedHidePercentageCheck();
protected:
    afx_msg LRESULT OnStaticClicked(WPARAM wParam, LPARAM lParam);
public:
    afx_msg void OnBnClickedSpecifyEachItemColorCheck();
    afx_msg void OnCbnSelchangeDoubleClickCombo();
    afx_msg void OnCbnCloseupDoubleClickCombo();
    afx_msg void OnBnClickedHorizontalArrangeCheck();
    afx_msg void OnBnClickedShowStatusBarCheck();
    afx_msg void OnBnClickedSeparateValueUnitCheck();
    afx_msg void OnBnClickedUnitByteRadio();
    afx_msg void OnBnClickedUnitBitRadio();
    afx_msg void OnBnClickedShowToolTipChk();
    afx_msg void OnBnClickedDefaultStyleButton();
    afx_msg void OnDestroy();
    afx_msg void OnBnClickedBrowseButton();
    afx_msg void OnBnClickedCMGraphBarRadio();
    afx_msg void OnBnClickedCMGraphPLOTRadio();
    afx_msg void OnBnClickedBackgroundTransparentCheck();
    afx_msg void OnBnClickedDisplayTextSettingButton();
    afx_msg void OnCbnSelchangeMemoryDisplayCombo();
    afx_msg void OnBnClickedShowDashedBox();
    afx_msg void OnBnClickedSetOrderButton();
    afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
    afx_msg void OnEnChangeItemSpaceEdit();
    afx_msg void OnEnChangeVerticalMarginEdit();
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
    afx_msg void OnBnClickedShowNetSpeedFigureCheck();
    afx_msg void OnCbnSelchangeNetSpeedFigureMaxValueUnitCombo();
    afx_msg void OnEnChangeNetSpeedFigureMaxValueEdit();
    afx_msg void OnBnClickedGdiRadio();
    afx_msg void OnBnClickedD2dRadio();
    afx_msg void OnBnClickedEnableColorEmojiCheck();
    afx_msg void OnCbnSelchangeDigitNumberCombo();
    afx_msg void OnBnClickedWin11SettingsButton();
    afx_msg void OnBnClickedTaskbarWndInSecondaryDisplayCheck();
    afx_msg void OnCbnSelchangeDisplayToShowTaskbarWndCombo();
    afx_msg void OnBnClickedUsageGraphFollowSystemCheck();
    afx_msg void OnEnChangeFontSizeEdit1();
};
