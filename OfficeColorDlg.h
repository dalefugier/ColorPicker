#pragma once

class COfficeColorDlg : public CMFCColorDialog
{
  DECLARE_DYNAMIC(COfficeColorDlg)

public:
  COfficeColorDlg(COLORREF clrInit = 0, DWORD dwFlags = 0, CWnd* pParentWnd = nullptr, HPALETTE hPal = NULL);
  virtual ~COfficeColorDlg() = default;

  void SetTitle(const wchar_t* pszTitle);

  int GetCurrentTab() const;
  void SetCurrentTab(int tab);

protected:
  virtual BOOL OnInitDialog();
  virtual void OnOK();
  DECLARE_MESSAGE_MAP()

protected:
  CString m_strTitle;
  int m_tab;
};

