#pragma once

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN                             // Exclude rarely-used stuff from Windows headers
#endif

#define RHINO_V6_READY                           // This plug-in is Rhino 6 ready
#define RHINO_SDK_MFC                            // This plug-in can use Rhino 6 MFC classes

#if defined(RHINO_DEBUG_PLUGIN) && defined(_DEBUG)
#error Do not define _DEBUG - use RHINO_DEBUG_PLUGIN instead
#endif

#include "RhinoSdkStdafxPreamble.h"              // Rhino SDK Preamble

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS       // some CString constructors will be explicit

#include <afxwin.h>                              // MFC core and standard components
#include <afxext.h>                              // MFC extensions

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxole.h>                              // MFC OLE classes
#include <afxodlgs.h>                            // MFC OLE dialog classes
#include <afxdisp.h>                             // MFC Automation classes
#endif // _AFX_NO_OLE_SUPPORT

#include <afxdtctl.h>                            // MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>                              // MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxvisualmanagerwindows.h>             // MFC CMFCVisualManager class
#include <afxcolordialog.h>                      // MFC CMFCColorDialog class
#include <afxcolorpropertysheet.h>               // MFC CMFCColorPropertySheet class

#if defined(_M_X64) && defined(WIN32) && defined(WIN64)
#undef WIN32
#endif

// Rhino SDK classes
#include "RhinoSdk.h"                            // Rhino SDK classes
#include "RhRdkHeaders.h"                        // Rhino RDK classes

#if defined(RHINO_DEBUG_PLUGIN)
#define _DEBUG
#endif

#include "rhinoSdkPlugInLinkingPragmas.h"        // Rhino SDK linking pragmas

// Manifest for ComCtl32.dll Version 6
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='amd64' publicKeyToken='6595b64144ccf1df' language='*'\"")
