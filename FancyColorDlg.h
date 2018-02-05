#include "Dib.h"
#include "Common.h"
#include "Resource.h"

class CFancyColorDlg : public CRhinoDialog
{
public:
  CFancyColorDlg(COLORREF c, CWnd* pParent = NULL);
  ~CFancyColorDlg();

  COLORREF GetColor() { return color.color(); };
  void SetTitle(const wchar_t* pszTitle);

  enum { IDD = IDD_DIALOG_COLORS };

protected:
  virtual void DoDataExchange(CDataExchange* pDX);

protected:
  afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
  afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
  afx_msg void OnMouseMove(UINT nFlags, CPoint point);
  afx_msg void OnSysColorChange();
  afx_msg void OnPaint();
  virtual BOOL OnInitDialog();
  afx_msg void OnChangeEditBlue();
  afx_msg void OnChangeEditGreen();
  afx_msg void OnChangeEditHue();
  afx_msg void OnChangeEditRed();
  afx_msg void OnChangeEditSat();
  afx_msg void OnChangeEditVal();
  DECLARE_MESSAGE_MAP()

  void DrawFilledColor(CDC *pDC, CRect cr, COLORREF c);
  void DrawLines(CDC *pDC);
  void DrawXorRect(CDC *pDC, CRect& cr);
  void CalcSlopes();
  void CalcCuboid();

  void CreateBrightDIB();
  void SetDIBPalette();
  void DrawMarkers(CDC *pDC);
  void TrackPoint(CPoint pt);
  void CalcRects();

  BOOL InCircle(CPoint pt);
  BOOL InBright(CPoint pt);

  void SetSpinVals();
  void SetEditVals();
  void DrawAll();

  void DrawRGB(CDC *pDC);
  void DrawHSB(CDC *pDC);

  void LoadMappedBitmap(CRhinoDib& bitmap, UINT nIdResource, CSize& size);

private:
  CRhinoDib m_RgbBitmap, m_HsbBitmap;

  CDC memDC;
  CPoint m_Centre;
  CDIB m_BrightDIB;
  int rgbWidth, rgbHeight;
  int hsbWidth, hsbHeight;

  int m_nMouseIn;
  CRect m_CurrentRect, brightMark;
  CRect brightRect;

  HSVType hsvColor;

  RGBType color, m_OldColor;
  CPoint Vertex, Top, Left, Right;
  CRect  rects[3];
  CPoint m_Cuboid[8];
  BOOL m_bInMouse;
  int nIndex;
  int RedLen, GreenLen, BlueLen;
  LineDesc lines[3];


  CRect rgbRect;
  CRect hsbRect;
  CRect OldColorRect, NewColorRect;

  BOOL m_bInitOver, m_bInDrawAll;
  CString m_strTitle;
};
