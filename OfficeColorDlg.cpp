#include "stdafx.h"
#include "OfficeColorDlg.h"

IMPLEMENT_DYNAMIC(COfficeColorDlg, CMFCColorDialog)

COfficeColorDlg::COfficeColorDlg(COLORREF clrInit, DWORD dwFlags, CWnd* pParentWnd, HPALETTE hPal)
  : CMFCColorDialog(clrInit, dwFlags, pParentWnd, hPal)
{
  m_strTitle = L"Select Color";
  m_tab = 0;
}

BEGIN_MESSAGE_MAP(COfficeColorDlg, CMFCColorDialog)
END_MESSAGE_MAP()

BOOL COfficeColorDlg::OnInitDialog()
{
  CMFCColorDialog::OnInitDialog();

  SetWindowText(m_strTitle);

  m_pPropSheet->SetActivePage(m_tab);

  return TRUE;
}

void COfficeColorDlg::SetTitle(const wchar_t* pszTitle)
{
  m_strTitle = pszTitle;
}

int COfficeColorDlg::GetCurrentTab() const
{
  return m_tab;
}

void COfficeColorDlg::SetCurrentTab(int tab)
{
  m_tab = (0 == tab) ? 0 : 1;
}

void COfficeColorDlg::OnOK()
{
  if (nullptr != m_pPropSheet)
    m_tab = m_pPropSheet->GetActiveIndex();
  else
    m_tab = 0;
  CMFCColorDialog::OnOK();
}
