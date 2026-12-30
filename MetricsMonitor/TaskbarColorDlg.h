#pragma once
#include "ColorStatic.h"
#include "afxwin.h"
#include "ColorSettingListCtrl.h"
#include "BaseDialog.h"
#include <functional>

// CTaskbarColorDlg dialog

class CTaskbarColorDlg : public CBaseDialog
{
	DECLARE_DYNAMIC(CTaskbarColorDlg)

public:
	CTaskbarColorDlg(const std::map<CommonDisplayItem, TaskbarItemColor>& colors, CWnd* pParent = NULL);   // Standard constructor
	virtual ~CTaskbarColorDlg();

    const std::map<CommonDisplayItem, TaskbarItemColor>& GetColors() const { return m_colors; }
    void SetApplyCallback(std::function<void(const std::map<CommonDisplayItem, TaskbarItemColor>&)> cb) { m_apply_cb = std::move(cb); }

	// Dialog data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_TASKBAR_COLOR_DIALOG };
#endif

protected:
    std::map<CommonDisplayItem, TaskbarItemColor> m_colors;
    std::function<void(const std::map<CommonDisplayItem, TaskbarItemColor>&)> m_apply_cb;
    CColorSettingListCtrl m_list_ctrl;
    CButton m_restore_btn;
    CStatic m_tip_label;
    std::vector<CommonDisplayItem> m_ordered_items;
    bool m_picking_color{};
    int m_flash_ticks{};
    int m_flash_row{ -1 };

    void PopulateList(const std::vector<int>* override_order = nullptr);
    void LayoutControls();
    void AutoFitHeightAndColumns();
    void PickColorAt(int index, int col);
    virtual CString GetDialogName() const override;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
    void ReloadOrder(const std::vector<int>& item_order);
    void FlashItem(CommonDisplayItem item, bool singlePulse = false);
    afx_msg void OnDestroy();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnBnClickedRestoreDefaultButton();
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnNMClickList1(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMDblclkList1(NMHDR *pNMHDR, LRESULT *pResult);
};
