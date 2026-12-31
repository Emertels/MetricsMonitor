#pragma once
#include <functional>


// CTabCtrlEx

class CTabCtrlEx : public CTabCtrl
{
	DECLARE_DYNAMIC(CTabCtrlEx)

public:
	CTabCtrlEx();
	virtual ~CTabCtrlEx();

	void AddWindow(CWnd* pWnd, LPCTSTR lable_text);		//Add a child window to the current tab control
	void SetCurTab(int index);
	void SetOnTabChanged(std::function<void(int)> cb) { m_on_tab_changed = std::move(cb); }
    CWnd* GetCurrentTab();
    void AdjustTabWindowSize();

protected:
    void CalSubWindowSize();

	DECLARE_MESSAGE_MAP()

protected:
	vector<CWnd*> m_tab_list;		//Store pointers to each child window of the tab control
	std::function<void(int)> m_on_tab_changed;
public:
	afx_msg void OnTcnSelchange(NMHDR *pNMHDR, LRESULT *pResult);
	virtual void PreSubclassWindow();

	CRect m_tab_rect;
    afx_msg void OnSize(UINT nType, int cx, int cy);
};


