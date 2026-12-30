#pragma once
#include "afxdialogex.h"
#include "SpinEdit.h"
#include "BaseDialog.h"
#include <functional>

// CWin11TaskbarSettingDlg dialog

class CWin11TaskbarSettingDlg : public CBaseDialog
{
	DECLARE_DYNAMIC(CWin11TaskbarSettingDlg)

public:
	CWin11TaskbarSettingDlg(const TaskBarSettingData& data, CWnd* pParent = nullptr);   // Standard constructor
	virtual ~CWin11TaskbarSettingDlg();
    void SetApplyCallback(std::function<void(bool, int, int, bool, int)> cb) { m_apply_cb = std::move(cb); }

// Dialog data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_WIN11_TASKBAR_SETTING_DLG };
#endif

private:
    TaskBarSettingData m_data;
    std::function<void(bool, int, int, bool, int)> m_apply_cb;
    bool m_inited{ false };
    CSpinEdit m_window_offset_top_edit;
    CSpinEdit m_window_offset_left_edit;
    CSpinEdit m_widgets_width_edit;

protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual CString GetDialogName() const override;
    virtual bool InitializeControls() override;

    void EnableDlgCtrl(UINT id, bool enable);
    void ApplyLive();

	DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    afx_msg void OnBnClickedRestoreDefaultButton();
    afx_msg void OnChangedLive();
};
