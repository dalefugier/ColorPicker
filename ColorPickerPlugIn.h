#pragma once

class CColorPickerPlugIn : public CRhinoUtilityPlugIn
{
public:
  CColorPickerPlugIn();
  ~CColorPickerPlugIn() = default;

  // Required overrides
  const wchar_t* PlugInName() const override;
  const wchar_t* PlugInVersion() const override;
  GUID PlugInID() const override;
  
  // Additional overrides
  BOOL OnLoadPlugIn() override;
  void OnUnloadPlugIn() override;
  plugin_load_time PlugInLoadTime();

private:
  ON_wString m_plugin_version;
};

CColorPickerPlugIn& ColorPickerPlugIn();
