#include "StdAfx.h"
#include "rhinoSdkPlugInDeclare.h"
#include "ColorPickerPlugIn.h"
#include "Resource.h"

#pragma warning(push)
#pragma warning(disable : 4073)
#pragma init_seg(lib)
#pragma warning(pop)

RHINO_PLUG_IN_DECLARE
RHINO_PLUG_IN_NAME(L"ColorPicker");
RHINO_PLUG_IN_ID(L"336DA4AB-03D3-42CA-B1FB-313BFD4C1157");
RHINO_PLUG_IN_VERSION(__DATE__ "  " __TIME__)
RHINO_PLUG_IN_DESCRIPTION(L"ColorPicker plug-in for Rhinoceros®");
RHINO_PLUG_IN_ICON_RESOURCE_ID(IDI_ICON);
RHINO_PLUG_IN_DEVELOPER_ORGANIZATION(L"Robert McNeel & Associates");
RHINO_PLUG_IN_DEVELOPER_ADDRESS(L"3670 Woodland Park Avenue North\r\nSeattle WA 98103");
RHINO_PLUG_IN_DEVELOPER_COUNTRY(L"United States");
RHINO_PLUG_IN_DEVELOPER_PHONE(L"206-545-6877");
RHINO_PLUG_IN_DEVELOPER_FAX(L"206-545-7321");
RHINO_PLUG_IN_DEVELOPER_EMAIL(L"tech@mcneel.com");
RHINO_PLUG_IN_DEVELOPER_WEBSITE(L"http://www.rhino3d.com"); 
RHINO_PLUG_IN_UPDATE_URL(L"http://www.rhino3d.com");

// The one and only CColorPickerPlugIn object
static class CColorPickerPlugIn thePlugIn;

/////////////////////////////////////////////////////////////////////////////
// CColorPickerPlugIn definition

CColorPickerPlugIn& ColorPickerPlugIn()
{
  return thePlugIn;
}

CColorPickerPlugIn::CColorPickerPlugIn()
{
  m_plugin_version = RhinoPlugInVersion();
}

/////////////////////////////////////////////////////////////////////////////
// Required overrides

const wchar_t* CColorPickerPlugIn::PlugInName() const
{
  return RhinoPlugInName();
}

const wchar_t* CColorPickerPlugIn::PlugInVersion() const
{
  return m_plugin_version;
}

GUID CColorPickerPlugIn::PlugInID() const
{
  return ON_UuidFromString(RhinoPlugInId());
}

/////////////////////////////////////////////////////////////////////////////
// Additional overrides

BOOL CColorPickerPlugIn::OnLoadPlugIn()
{
  return TRUE;
}

void CColorPickerPlugIn::OnUnloadPlugIn()
{
}

CRhinoPlugIn::plugin_load_time CColorPickerPlugIn::PlugInLoadTime()
{
  return CRhinoPlugIn::load_plugin_at_startup;
}