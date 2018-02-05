#include "StdAfx.h"
#include "FancyColorDlg.h"
#include "OfficeColorDlg.h"
#include "WindowsColorDlg.h"

class CFancyColorDialog;
class COfficeColorDialog;
class CWindowsColorDialog;

////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////
//
// BEGIN ColorPicker command
//

#pragma region ColorPicker command

class CCommandColorPicker : public CRhinoCommand
{
public:
  CCommandColorPicker();
  ~CCommandColorPicker() = default;
  UUID CommandUUID() override
  {
    // {4BD21D56-CCCA-46B0-82CA-41E9B418A137}
    static const GUID ColorPickerCommand_UUID =
    { 0x4BD21D56, 0xCCCA, 0x46B0,{ 0x82, 0xCA, 0x41, 0xE9, 0xB4, 0x18, 0xA1, 0x37 } };
    return ColorPickerCommand_UUID;
  }
  const wchar_t* EnglishCommandName() override { return L"ColorPicker"; }
  CRhinoCommand::result RunCommand(const CRhinoCommandContext& context) override;

public:
  void LoadProfile(LPCTSTR lpszSection, CRhinoProfileContext& pc);
  void SaveProfile(LPCTSTR lpszSection, CRhinoProfileContext& pc);

  enum class ColorPicker : unsigned int
  {
    Rhino = 1,
    Fancy,
    Office,
    Windows,
  };

  ColorPicker ColorPickerFromInt(int value);
  ON_wString ColorPickerName(ColorPicker picker);

  void SetPicker(ColorPicker picker);
  void ClearPicker();

public:
  ColorPicker m_current_picker;

  // Fancy color dialog
  CFancyColorDialog* m_pFancy;

  // Office color dialog
  COfficeColorDialog* m_pOffice;
  int m_office_tab;

  // Windows color dialog
  CWindowsColorDialog* m_pWindows;
  ON_SimpleArray<COLORREF> m_windows_colors;

};

// The one and only CCommandColorPicker object
static class CCommandColorPicker theColorPickerCommand;

////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////

class CFancyColorDialog : public CRhinoReplaceColorDialog
{
public:
  CFancyColorDialog();
  bool ColorDialog(HWND hWndParent, ON_Color& color, bool bButtonColors, const wchar_t* pszTitle = nullptr) override;
};

CFancyColorDialog::CFancyColorDialog()
  : CRhinoReplaceColorDialog(::AfxGetStaticModuleState())
{
}

bool CFancyColorDialog::ColorDialog(HWND hWndParent, ON_Color& color, bool bButtonColors, const wchar_t* pszTitle)
{
  CFancyColorDlg dlg((COLORREF)color, CWnd::FromHandle(hWndParent));
  if (pszTitle && pszTitle[0])
    dlg.SetTitle(pszTitle);

  if (IDOK != dlg.DoModal())
    return false;

  color = dlg.GetColor();

  return true;
}

////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////

class COfficeColorDialog : public CRhinoReplaceColorDialog
{
public:
  COfficeColorDialog();
  bool ColorDialog(HWND hWndParent, ON_Color& color, bool bButtonColors, const wchar_t* pszTitle = nullptr) override;
};

COfficeColorDialog::COfficeColorDialog()
  : CRhinoReplaceColorDialog(::AfxGetStaticModuleState())
{
}

bool COfficeColorDialog::ColorDialog(HWND hWndParent, ON_Color& color, bool bButtonColors, const wchar_t* pszTitle)
{
  COfficeColorDlg dlg((COLORREF)color, 0, CWnd::FromHandle(hWndParent), 0);
  dlg.SetCurrentTab(theColorPickerCommand.m_office_tab);
  if (pszTitle && pszTitle[0])
    dlg.SetTitle(pszTitle);

  if (IDOK != dlg.DoModal())
    return false;

  color = dlg.GetColor();
  theColorPickerCommand.m_office_tab = dlg.GetCurrentTab();

  return true;
}

////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////

class CWindowsColorDialog : public CRhinoReplaceColorDialog
{
public:
  CWindowsColorDialog();
  bool ColorDialog(HWND hWndParent, ON_Color& color, bool bButtonColors, const wchar_t* pszTitle = nullptr) override;
};

CWindowsColorDialog::CWindowsColorDialog()
  : CRhinoReplaceColorDialog(::AfxGetStaticModuleState())
{
}

bool CWindowsColorDialog::ColorDialog(HWND hWndParent, ON_Color& color, bool bButtonColors, const wchar_t* pszTitle)
{
  CWindowsColorDlg dlg((COLORREF)color, CC_ANYCOLOR | CC_FULLOPEN, CWnd::FromHandle(hWndParent));
  dlg.m_cc.lpCustColors = theColorPickerCommand.m_windows_colors.Array();
  if (pszTitle && pszTitle[0])
    dlg.SetTitle(pszTitle);
  
  if (IDOK != dlg.DoModal())
    return false;
  
  color = dlg.GetColor();

  return true;
}

////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////

CCommandColorPicker::CCommandColorPicker()
  : m_pFancy(nullptr)
  , m_pOffice(nullptr)
  , m_pWindows(nullptr)
  , m_office_tab(0)
{
  m_windows_colors.SetCapacity(16);
  m_windows_colors.SetCount(16);
  for (int i = 0; i < 16; i++)
    m_windows_colors[i] = RGB(255, 255, 255);
}

void CCommandColorPicker::LoadProfile(LPCTSTR lpszSection, CRhinoProfileContext& pc)
{
  int picker = (int)CCommandColorPicker::ColorPicker::Rhino;
  if (pc.LoadProfileInt(lpszSection, L"default_picker", &picker))
    SetPicker(ColorPickerFromInt(picker));

  ON_wString str = L"windows_color_%d";
  for (int i = 0; i < 16; i++)
  {
    COLORREF cf = RGB(255, 255, 255);
    str.Format(L"windows_color_%d", i);
    if (pc.LoadProfileColor(lpszSection, str, &cf))
      m_windows_colors[i] = cf;
  }

  int tab = 0;
  if (pc.LoadProfileInt(lpszSection, L"office_tab", &tab))
    m_office_tab = RHINO_CLAMP(tab, 0, 1);
}

void CCommandColorPicker::SaveProfile(LPCTSTR lpszSection, CRhinoProfileContext& pc)
{
  pc.SaveProfileInt(lpszSection, L"default_picker", (int)m_current_picker);

  ON_wString str = L"windows_color_%d";
  for (int i = 0; i < 16; i++)
  {
    str.Format(L"windows_color_%d", i);
    pc.SaveProfileColor(lpszSection, str, m_windows_colors[i]);
  }

  pc.SaveProfileInt(lpszSection, L"office_tab", m_office_tab);
}


CCommandColorPicker::ColorPicker CCommandColorPicker::ColorPickerFromInt(int value)
{
  switch (value)
  {
  ON_ENUM_FROM_UNSIGNED_CASE(CCommandColorPicker::ColorPicker::Rhino);
  ON_ENUM_FROM_UNSIGNED_CASE(CCommandColorPicker::ColorPicker::Fancy);
  ON_ENUM_FROM_UNSIGNED_CASE(CCommandColorPicker::ColorPicker::Office);
  ON_ENUM_FROM_UNSIGNED_CASE(CCommandColorPicker::ColorPicker::Windows);
  }
  ON_ERROR("Invalid color picker as unsigned value");
  return (CCommandColorPicker::ColorPicker::Rhino);
}

ON_wString CCommandColorPicker::ColorPickerName(CCommandColorPicker::ColorPicker picker)
{
  ON_wString str;
  switch (picker)
  {
  case CCommandColorPicker::ColorPicker::Rhino: str = L"Default"; break;
  case CCommandColorPicker::ColorPicker::Fancy: str = L"Fancy"; break;
  case CCommandColorPicker::ColorPicker::Office: str = L"Office"; break;
  case CCommandColorPicker::ColorPicker::Windows: str = L"Windows"; break;
  default: str = L"Default"; break;
  }
  return str;
}

void CCommandColorPicker::ClearPicker()
{
  if (nullptr != m_pFancy)
  {
    delete m_pFancy;
    m_pFancy = nullptr;
  }
  if (nullptr != m_pOffice)
  {
    delete m_pOffice;
    m_pOffice = nullptr;
  }
  if (nullptr != m_pWindows)
  {
    delete m_pWindows;
    m_pWindows = nullptr;
  }
  m_current_picker = CCommandColorPicker::ColorPicker::Rhino;
}

void CCommandColorPicker::SetPicker(ColorPicker picker )
{
  ClearPicker();

  switch (picker)
  {
  case CCommandColorPicker::ColorPicker::Rhino:
    m_current_picker = CCommandColorPicker::ColorPicker::Rhino;
    break;

  case CCommandColorPicker::ColorPicker::Fancy:
  {
    m_pFancy = new CFancyColorDialog();
    if (m_pFancy)
      m_current_picker = CCommandColorPicker::ColorPicker::Fancy;
  }
  break;

  case CCommandColorPicker::ColorPicker::Office:
  {
    m_pOffice = new COfficeColorDialog();
    if (m_pOffice)
      m_current_picker = CCommandColorPicker::ColorPicker::Office;
  }
  break;

  case CCommandColorPicker::ColorPicker::Windows:
  {
    m_pWindows = new CWindowsColorDialog();
    if (m_pWindows)
      m_current_picker = CCommandColorPicker::ColorPicker::Windows;
  }
  break;
  }
}


CRhinoCommand::result CCommandColorPicker::RunCommand(const CRhinoCommandContext& context)
{
  RhinoApp().Print(L"The current color picker is %s\n", (const wchar_t*)ColorPickerName(m_current_picker));

  CRhinoGetOption go;
  go.SetCommandPrompt(L"Choose color picker");
  go.AcceptNothing();

  go.AddCommandOption(RHCMDOPTNAME(ColorPickerName(CCommandColorPicker::ColorPicker::Rhino)));
  go.AddCommandOption(RHCMDOPTNAME(ColorPickerName(CCommandColorPicker::ColorPicker::Fancy)));
  go.AddCommandOption(RHCMDOPTNAME(ColorPickerName(CCommandColorPicker::ColorPicker::Office)));
  go.AddCommandOption(RHCMDOPTNAME(ColorPickerName(CCommandColorPicker::ColorPicker::Windows)));

  CRhinoGet::result res = go.GetOption();
  if (res == CRhinoGet::nothing)
    return CRhinoCommand::nothing;
  else if (res != CRhinoGet::option)
    return CRhinoCommand::cancel;

  const CRhinoCommandOption* option = go.Option();
  if (nullptr == option)
    return CRhinoCommand::failure;

  SetPicker(ColorPickerFromInt(option->m_option_index));

  return CRhinoCommand::success;
}

#pragma endregion

//
// END ColorPicker command
//
////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////
