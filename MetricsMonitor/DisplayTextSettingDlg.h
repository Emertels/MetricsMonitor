#pragma once
#include "BaseDialog.h"
#include "CommonData.h"
#include "ListCtrlEx.h"
#include <functional>

// CDisplayTextSettingDlg dialog

class CDisplayTextSettingDlg : public CBaseDialog
{
	DECLARE_DYNAMIC(CDisplayTextSettingDlg)

public:
	CDisplayTextSettingDlg(const DispStrings& display_texts, bool main_window_text = false, CWnd* pParent = nullptr);   // Standard constructor
	virtual ~CDisplayTextSettingDlg();
    void SetApplyCallback(std::function<void(const DispStrings&)> cb) { m_apply_cb = std::move(cb); }

// Dialog data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DISPLAY_TEXT_SETTINGS_DIALOG };
#endif

private:
    DispStrings m_display_texts;
    std::function<void(const DispStrings&)> m_apply_cb;

    CListCtrlEx m_list_ctrl;
    CButton m_chk_abbreviate;
    CStatic m_tip_label;
    std::vector<CommonDisplayItem> m_ordered_items;
    bool m_main_window_text{ false };       //If true, applies to main window text settings; otherwise applies to taskbar window settings
    CMenu m_menu;
    int m_item_selected{ -1 };
    int m_flash_row{ -1 };
    int m_flash_ticks{};
    bool m_flash_on{ false };

protected:
    virtual CString GetDialogName() const override;
    CommonDisplayItem GetDisplayItem(int row);
    void PopulateList(const std::vector<int>* override_order = nullptr);
    void SaveListTextsToMap();
    void ApplyLive();
    void LayoutControls();

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    virtual void OnCancel();
    afx_msg void OnBnClickedRestoreDefaultButton();
    afx_msg void OnRestoreDefault();
    afx_msg void OnNMRClickList1(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnInitMenu(CMenu* pMenu);
    void AutoFitHeightAndColumns();
    void UpdateListColumns();
    void ReloadOrder(const std::vector<int>& item_order);
    void FlashItem(CommonDisplayItem item);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnNMClickList1(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnListCustomDraw(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnDestroy();
    afx_msg void OnBnClickedAbbreviateCheck();
};
