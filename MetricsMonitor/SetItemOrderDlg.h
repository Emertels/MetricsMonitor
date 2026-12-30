#pragma once
#include "BaseDialog.h"
#include <functional>

// Dark-mode owner-drawn checklist box with Fluent GDI+ checkboxes
class CDarkCheckListBox : public CCheckListBox
{
public:
    void SetFlashRow(int row, bool on);
    void SetShowActiveDot(bool show) { m_show_active_dot = show; }
    virtual BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult) override;
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDIS) override;
    virtual void DrawCheck(CDC* pDC, CRect rect, INT nCheck);
    virtual BOOL PreTranslateMessage(MSG* pMsg) override;
    DECLARE_MESSAGE_MAP()
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg void OnNcPaint();
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
private:
    int m_flash_row{ -1 };
    bool m_flash_on{ false };
    bool m_show_active_dot{ false };
};

// CSetItemOrderDlg dialog

class CSetItemOrderDlg : public CBaseDialog
{
    DECLARE_DYNAMIC(CSetItemOrderDlg)

public:
    CSetItemOrderDlg(CWnd* pParent = nullptr);   // Standard constructor
    virtual ~CSetItemOrderDlg();

    //Set/get display order
    void SetItemOrder(const std::vector<int>& item_order);
    const std::vector<int>& GetItemOrder() const;

    //Set/get display items
    void SetDisplayItem(const DisplayItemSet& display_item);
    DisplayItemSet GetDisplayItem() const;

    void SetPluginDisplayItem(const StringSet& plugin_item);
    const StringSet& GetPluginDisplayItem() const;
    void SetApplyCallback(std::function<void(const std::vector<int>&, const DisplayItemSet&, const StringSet&)> cb) { m_apply_cb = std::move(cb); }

    // Dialog data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_SELECT_ORDER_DIALOG };
#endif

private:
    CTaskbarItemOrderHelper m_item_order;   //Order of displayed items
    CDarkCheckListBox m_list_ctrl;
    CStatic m_tip_label;
    DisplayItemSet m_display_item;        //Built-in items to display
    StringSet m_plugin_item;            //Plugin items to display
    std::vector<CommonDisplayItem> m_all_displayed_item;    //All items displayed in the list

protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    void ShowItem();
    void EnableCtrl(int list_selected);
    void EnableDlgCtrl(UINT id, bool enable);
    void AutoSizeRightButtons();
    void LayoutOrderControls();
    void ApplyLive();
    int m_right_btn_w{};
    int m_min_list_w{};
    int m_flash_row{ -1 };
    int m_flash_ticks{};
    std::function<void(const std::vector<int>&, const DisplayItemSet&, const StringSet&)> m_apply_cb;

    bool GetItemChecked(CommonDisplayItem item);
    void SaveItemChecked(CommonDisplayItem item, bool checked);

    // Inherited via CBaseDialog
    virtual CString GetDialogName() const override;

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    afx_msg void OnBnClickedMoveUpButton();
    afx_msg void OnBnClickedMoveDownButton();
    afx_msg void OnBnClickedRestoreDefaultButton();
    afx_msg void OnLbnSelchangeList1();
    afx_msg void OnCheckChanged();
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnDestroy();
    void FlashItem(CommonDisplayItem item);
    virtual void OnOK();
};
