#pragma once
#include "afxdialogex.h"
#include "BaseDialog.h"
#include <functional>

// CSkinAutoAdaptSettingDlg dialog

class CSkinAutoAdaptSettingDlg : public CBaseDialog
{
	DECLARE_DYNAMIC(CSkinAutoAdaptSettingDlg)

public:
	CSkinAutoAdaptSettingDlg(CWnd* pParent = nullptr);   // Standard constructor
	virtual ~CSkinAutoAdaptSettingDlg();

    int GetDarkModeSkin() const { return m_dark_mode_skin; }
    int GetLightModeSkin() const { return m_light_mode_skin; }
    void SetApplyCallback(std::function<void(int, int)> cb) { m_apply_cb = std::move(cb); }
    void SetAnchorWindow(HWND hAnchor) { m_anchor_hwnd = hAnchor; }

// Dialog data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SKIN_AUTO_ADAPT_DLG };
#endif

private:
    CComboBox m_dark_mode_skin_combo;
    CComboBox m_light_mode_skin_combo;

    int m_dark_mode_skin{};
    int m_light_mode_skin{};
    std::function<void(int, int)> m_apply_cb;
    HWND m_anchor_hwnd{};
    void ApplyModularLayoutAndCenter();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual CString GetDialogName() const override;
    virtual bool InitializeControls() override;

	DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    virtual void RefreshLanguage() override;
    afx_msg void OnChangedLive();
};
