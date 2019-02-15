#include "stdafx.h"
#include "ColorPickerApp.h"

BEGIN_MESSAGE_MAP(CColorPickerApp, CWinApp)
END_MESSAGE_MAP()

// The one and only CColorPickerApp object
CColorPickerApp theApp;

BOOL CColorPickerApp::InitInstance()
{
  INITCOMMONCONTROLSEX InitCtrls;
  InitCtrls.dwSize = sizeof(InitCtrls);
  InitCtrls.dwICC = ICC_WIN95_CLASSES;
  InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();

  // Activate "Windows Native" visual manager for enabling themes in MFC controls
  CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));


	return TRUE;
}

int CColorPickerApp::ExitInstance()
{
  return CWinApp::ExitInstance();
}
