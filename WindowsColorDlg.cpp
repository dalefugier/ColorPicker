/////////////////////////////////////////////////////////////////////////////
// WindowsColorDlg.cpp

#include "stdafx.h"
#include "WindowsColorDlg.h"

IMPLEMENT_DYNAMIC(CWindowsColorDlg, CColorDialog)

CWindowsColorDlg::CWindowsColorDlg(COLORREF clrInit, DWORD dwFlags, CWnd* pParentWnd)
  : CColorDialog(clrInit, dwFlags, pParentWnd)
{
  m_strTitle = L"Select Color";
}

BEGIN_MESSAGE_MAP(CWindowsColorDlg, CColorDialog)
END_MESSAGE_MAP()

BOOL CWindowsColorDlg::OnInitDialog()
{
  CColorDialog::OnInitDialog();

  SetWindowText(m_strTitle);

  return TRUE;
}

void CWindowsColorDlg::SetTitle(const wchar_t* pszTitle)
{
  m_strTitle = pszTitle;
}
