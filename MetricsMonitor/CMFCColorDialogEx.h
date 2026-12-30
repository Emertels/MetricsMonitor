#pragma once
#include <functional>
#include <string>


// CMFCColorDialogEx

class CMFCColorDialogEx : public CMFCColorDialog
{
	//DECLARE_DYNAMIC(CMFCColorDialogEx)

public:
	CMFCColorDialogEx(COLORREF clrInit = 0, DWORD dwFlags = 0 /* reserved */, CWnd* pParentWnd = NULL, HPALETTE hPal = NULL);
	virtual ~CMFCColorDialogEx();

	// Opens a true modeless color picker so the owner window stays interactive and movable.
	static CMFCColorDialogEx* OpenModeless(
		COLORREF clrInit,
		HWND hOwner,
		std::function<void(COLORREF)> onOk,
		std::function<void()> onClose = nullptr,
		COLORREF companionColor = CLR_INVALID,
		std::function<void(COLORREF)> onPreview = nullptr,
		const std::wstring& targetKey = L"");
	static void CloseActiveModeless();

protected:
	CFont m_dlg_font;
	bool m_modeless{ false };
	HWND m_owner_hwnd{ nullptr };
	std::function<void(COLORREF)> m_on_ok;
	std::function<void()> m_on_close;
	static CMFCColorDialogEx* s_active_modeless;

protected:
	DECLARE_MESSAGE_MAP()

	virtual BOOL OnInitDialog() override;
	virtual void OnOK() override;
	virtual void OnCancel() override;
	virtual void PostNcDestroy() override;
};


