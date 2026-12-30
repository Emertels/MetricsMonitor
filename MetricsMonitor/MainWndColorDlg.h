#pragma once
#include "ColorStatic.h"
#include "afxwin.h"
#include "ColorSettingListCtrl.h"
#include "BaseDialog.h"
#include <functional>

// CMainWndColorDlg dialog

class CMainWndColorDlg : public CBaseDialog
{
	DECLARE_DYNAMIC(CMainWndColorDlg)

public:
    CMainWndColorDlg(const std::map<CommonDisplayItem, COLORREF>& colors, const std::map<CommonDisplayItem, COLORREF>& value_colors = {}, CWnd* pParent = NULL);   // Standard constructor
	virtual ~CMainWndColorDlg();

    const std::map<CommonDisplayItem, COLORREF>& GetColors() const { return m_colors; }
    const std::map<CommonDisplayItem, COLORREF>& GetValueColors() const { return m_value_colors; }
    void SetApplyCallback(std::function<void(const std::map<CommonDisplayItem, COLORREF>&, const std::map<CommonDisplayItem, COLORREF>&)> cb) { m_apply_cb = std::move(cb); }

// Dialog data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MAIN_COLOR_DIALOG };
#endif
protected:
    std::map<CommonDisplayItem, COLORREF> m_colors;
    std::map<CommonDisplayItem, COLORREF> m_value_colors;
    std::function<void(const std::map<CommonDisplayItem, COLORREF>&, const std::map<CommonDisplayItem, COLORREF>&)> m_apply_cb;
    CColorSettingListCtrl m_list_ctrl;
    CButton m_restore_btn;
    CStatic m_tip_label;
    std::vector<CommonDisplayItem> m_ordered_items;
    bool m_picking_color{};
    int m_flash_row{ -1 };
    int m_flash_ticks{ 0 };
    bool m_flash_on{ false };

    void PickColorAt(int index, int col);
    void LayoutControls();
    virtual CString GetDialogName() const override;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
    void ReloadColors(const std::map<CommonDisplayItem, COLORREF>& colors, const std::map<CommonDisplayItem, COLORREF>& value_colors = {});
    void FlashItem(CommonDisplayItem item, bool singlePulse = false);
    afx_msg void OnBnClickedRestoreDefaultButton();
    afx_msg void OnNMClickList1(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMDblclkList1(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnDestroy();
};
