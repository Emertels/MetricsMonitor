// ComboBox2.cpp: implementation file
//

#include "stdafx.h"
#include "ComboBox2.h"


// CComboBox2

IMPLEMENT_DYNAMIC(CComboBox2, CComboBox)

CComboBox2::CComboBox2()
{

}

CComboBox2::~CComboBox2()
{
}


void CComboBox2::SetMouseWheelEnable(bool enable)
{
    m_mouse_wheel_enable = enable;
}

BEGIN_MESSAGE_MAP(CComboBox2, CComboBox)
END_MESSAGE_MAP()



// CComboBox2 message handlers




BOOL CComboBox2::PreTranslateMessage(MSG* pMsg)
{
    // TODO: Add specialized code here and/or call the base class
    //If m_mouse_wheel_enable is false, ignore mouse wheel messages
    if (pMsg->message == WM_MOUSEWHEEL && !m_mouse_wheel_enable)
    {
        //Forward mouse wheel message to the parent window
        CWnd* pParent = GetParent();
        pParent->SendMessage(WM_MOUSEWHEEL, pMsg->wParam, pMsg->lParam);
        return true;
    }

    return CComboBox::PreTranslateMessage(pMsg);
}
