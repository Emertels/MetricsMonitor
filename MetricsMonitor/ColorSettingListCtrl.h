#pragma once
#include "afxcmn.h"
#include "DrawCommon.h"
#include <functional>
class CColorSettingListCtrl :
	public CListCtrl
{
DECLARE_DYNAMIC(CColorSettingListCtrl)
public:
	CColorSettingListCtrl();
	~CColorSettingListCtrl();

    void SetItemColor(int row, int col, COLORREF color);
    COLORREF GetItemColor(int row, int col);
    void ClearColors() { m_colors.clear(); }
    void SetFlashRow(int row, bool on);
    void SetActiveCallback(std::function<bool(int)> cb) { m_active_cb = std::move(cb); }
	void SetDrawItemRangMargin(int margin) { m_margin = margin; }			//Set margin between drawn rectangle edge and cell border; larger values make the rectangle thinner, but cannot exceed half the list row height

protected:
	int m_margin{};
    int m_flash_row{ -1 };
    bool m_flash_on{ false };
    std::function<bool(int)> m_active_cb;
	std::map<int, std::map<int, COLORREF>> m_colors;	//Stores the color for each row and column

	DECLARE_MESSAGE_MAP()
	afx_msg void OnNMCustomdraw(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
};

