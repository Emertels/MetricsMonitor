#pragma once
#include "BaseDialog.h"
#include "BackupManager.h"
#include <vector>

class CBackupManagerDlg : public CBaseDialog
{
    DECLARE_DYNAMIC(CBackupManagerDlg)

public:
    explicit CBackupManagerDlg(CWnd* pParent = nullptr);
    virtual ~CBackupManagerDlg();

    static void OpenOrFocus();

protected:
    virtual CString GetDialogName() const override { return _T("BackupManagerDlg"); }
    virtual BOOL OnInitDialog() override;
    virtual void OnCancel() override;
    virtual void OnOK() override;
    virtual void RefreshLanguage() override;

    void BuildControls();
    void LoadSettingsToUI();
    void SaveSettingsFromUI();
    void RefreshBackupList();
    void RefreshStatusLabel(const wchar_t* customMsg = nullptr);
    void LayoutControls();

    CButton m_grp_schedule;
    CButton m_chk_auto;
    CStatic m_lbl_days;
    CEdit m_edit_days;
    CStatic m_lbl_time;
    CEdit m_edit_hour;
    CStatic m_lbl_colon;
    CEdit m_edit_min;
    CStatic m_lbl_max;
    CEdit m_edit_max;

    CButton m_grp_scope;
    CButton m_chk_main;
    CButton m_chk_taskbar;
    CButton m_chk_general;
    CButton m_chk_history;

    CStatic m_lbl_sort;
    CComboBox m_cmb_sort;
    CListCtrl m_list;
    CStatic m_lbl_status;
    CButton m_btn_create;
    CButton m_btn_restore;
    CButton m_btn_open_folder;
    CButton m_btn_delete;
    CButton m_btn_close;

    std::vector<BackupManager::BackupEntry> m_entries;
    bool m_loading{ false };

    DECLARE_MESSAGE_MAP()
public:
    afx_msg void OnBnClickedCreate();
    afx_msg void OnBnClickedRestore();
    afx_msg void OnBnClickedOpenFolder();
    afx_msg void OnBnClickedDelete();
    afx_msg void OnSettingsChanged();
    afx_msg void OnCbnSelchangeSort();
    afx_msg void OnSize(UINT nType, int cx, int cy);
};
