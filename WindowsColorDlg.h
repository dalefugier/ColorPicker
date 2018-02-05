#pragma once

class CWindowsColorDlg : public CColorDialog
{
  DECLARE_DYNAMIC(CWindowsColorDlg)

public:
  CWindowsColorDlg(COLORREF clrInit = 0, DWORD dwFlags = 0, CWnd* pParentWnd = nullptr);
  virtual ~CWindowsColorDlg() = default;

  void SetTitle(const wchar_t* pszTitle);

protected:
  virtual BOOL OnInitDialog();
  DECLARE_MESSAGE_MAP()

protected:
  CString m_strTitle;
};
