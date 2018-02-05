#include "stdafx.h"
#include "FancyColorDlg.h"
#include "Common.h"

#define RADUIS	100
#define IN_CIRCLE	1
#define IN_BRIGHT	2
#define IN_NOTHING 0

CFancyColorDlg::CFancyColorDlg(COLORREF c, CWnd* pParent)
  : CRhinoDialog(CFancyColorDlg::IDD, pParent)
{
  Vertex = CPoint(102, 108);
  Top = CPoint(102, 9);
  Left = CPoint(23, 147);
  Right = CPoint(181, 147);

  color.r = GetRValue(c);
  color.g = GetGValue(c);
  color.b = GetBValue(c);

  m_OldColor = color;
  hsvColor = color.toHSV();
  m_bInMouse = FALSE;
  m_bInitOver = FALSE;
  m_bInDrawAll = FALSE;
  m_strTitle = L"Select Color";
}

CFancyColorDlg::~CFancyColorDlg()
{
}

void CFancyColorDlg::SetTitle(const wchar_t* pszTitle)
{
  m_strTitle = pszTitle;
}

void CFancyColorDlg::DoDataExchange(CDataExchange* pDX)
{
  CRhinoDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CFancyColorDlg, CRhinoDialog)
  ON_WM_LBUTTONDOWN()
  ON_WM_LBUTTONUP()
  ON_WM_MOUSEMOVE()
  ON_WM_SYSCOLORCHANGE()
  ON_WM_PAINT()
  ON_EN_CHANGE(IDC_EDIT_BLUE, OnChangeEditBlue)
  ON_EN_CHANGE(IDC_EDIT_GREEN, OnChangeEditGreen)
  ON_EN_CHANGE(IDC_EDIT_HUE, OnChangeEditHue)
  ON_EN_CHANGE(IDC_EDIT_RED, OnChangeEditRed)
  ON_EN_CHANGE(IDC_EDIT_SAT, OnChangeEditSat)
  ON_EN_CHANGE(IDC_EDIT_VAL, OnChangeEditVal)
END_MESSAGE_MAP()

void CFancyColorDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
  if (hsbRect.PtInRect(point))
  {
    m_bInMouse = FALSE;
    if (InCircle(point))
      m_nMouseIn = IN_CIRCLE;
    else if (InBright(point))
      m_nMouseIn = IN_BRIGHT;
    else
      m_nMouseIn = IN_NOTHING;

    if (m_nMouseIn)
    {
      SetCapture();
      TrackPoint(point);
    }
  }
  else if (rgbRect.PtInRect(point))
  {
    m_nMouseIn = IN_NOTHING;
    if (rects[RED].PtInRect(point))
    {
      SetCapture();
      m_bInMouse = TRUE;
      nIndex = RED;
    }
    else if (rects[GREEN].PtInRect(point))
    {
      SetCapture();
      m_bInMouse = TRUE;
      nIndex = GREEN;
    }
    else if (rects[BLUE].PtInRect(point))
    {
      SetCapture();
      m_bInMouse = TRUE;
      nIndex = BLUE;
    }
  }

  CRhinoDialog::OnLButtonDown(nFlags, point);
}

void CFancyColorDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
  if (GetCapture() == this)
  {
    ReleaseCapture();
    m_bInMouse = FALSE;
  }

  CRhinoDialog::OnLButtonUp(nFlags, point);
}

void CFancyColorDlg::OnMouseMove(UINT nFlags, CPoint point)
{
  if (GetCapture() == this && m_nMouseIn)
  {
    TrackPoint(point);
  }
  else if (GetCapture() == this && m_bInMouse)
  {
    double val = 0.0;
    BOOL bChange = FALSE;
    if (nIndex == RED)
    {
      if (point.y > Vertex.y)
      {
        point.y = Vertex.y;
      }
      point.x = Vertex.x;
      val = Distance(point, Vertex);
      if (val > RedLen)
      {
        val = RedLen;
      }
      CClientDC dc(this);
      DrawLines(&dc);
      val = (val / RedLen) * 255;
      color.r = (int)val;
      CPoint pt;
      pt = PointOnLine(Vertex, Top, (color.r*RedLen) / 255, RedLen);
      rects[RED] = CRect(pt.x - RECT_WIDTH, pt.y - RECT_WIDTH, pt.x + RECT_WIDTH, pt.y + RECT_WIDTH);
      CalcCuboid();
      DrawLines(&dc);
      bChange = TRUE;
    }
    else if (nIndex == GREEN)
    {
      if (point.x > Vertex.x)
      {
        point.x = Vertex.x;
      }
      point.y = rects[GREEN].top + RECT_WIDTH;
      val = Distance(point, Vertex);
      if (val > GreenLen)
      {
        val = GreenLen;
      }
      CClientDC dc(this);
      DrawLines(&dc);
      val = (val / GreenLen) * 255;
      color.g = (int)val;
      CPoint pt;
      pt = PointOnLine(Vertex, Left, (color.g*GreenLen) / 255, GreenLen);
      rects[GREEN] = CRect(pt.x - RECT_WIDTH, pt.y - RECT_WIDTH, pt.x + RECT_WIDTH, pt.y + RECT_WIDTH);
      CalcCuboid();
      DrawLines(&dc);
      bChange = TRUE;
    }
    else if (nIndex == BLUE)
    {
      if (point.x < Vertex.x)
      {
        point.x = Vertex.x;
      }
      point.y = rects[BLUE].top + RECT_WIDTH;
      val = Distance(point, Vertex);
      if (val > BlueLen)
      {
        val = BlueLen;
      }
      CClientDC dc(this);
      DrawLines(&dc);
      val = (val / BlueLen) * 255;
      color.b = (int)val;
      CPoint pt;
      pt = PointOnLine(Vertex, Right, (color.b*GreenLen) / 255, BlueLen);
      rects[BLUE] = CRect(pt.x - RECT_WIDTH, pt.y - RECT_WIDTH, pt.x + RECT_WIDTH, pt.y + RECT_WIDTH);
      CalcCuboid();
      DrawLines(&dc);
      bChange = TRUE;
    }

    if (bChange)
    {
      hsvColor = color.toHSV();
      SetEditVals();
      CClientDC dc(this);
      DrawMarkers(&dc);
      CalcRects();
      SetDIBPalette();
      InvalidateRect(&brightRect, FALSE);
      DrawHSB(&dc);
    }
  }

  CRhinoDialog::OnMouseMove(nFlags, point);
}

void CFancyColorDlg::OnPaint()
{
  CPaintDC dc(this); // device context for painting
  DrawFilledColor(&dc, OldColorRect, m_OldColor.color());
  DrawHSB(&dc);
  DrawRGB(&dc);
}

BOOL CFancyColorDlg::OnInitDialog()
{
  //EnableSaveDialogPositionAndSize( TRUE, L"FancyColorPicker" );

  CRhinoDialog::OnInitDialog();

  SetWindowText(m_strTitle);

  GetDlgItem(IDC_STATIC_RGB_RECT)->GetWindowRect(&rgbRect);
  GetDlgItem(IDC_STATIC_HSB_RECT)->GetWindowRect(&hsbRect);

  ScreenToClient(&rgbRect);
  ScreenToClient(&hsbRect);

  GetDlgItem(IDC_STATIC_OLD)->GetWindowRect(&OldColorRect);
  GetDlgItem(IDC_STATIC_NEW)->GetWindowRect(&NewColorRect);

  ScreenToClient(&OldColorRect);
  ScreenToClient(&NewColorRect);

  CWindowDC dc(NULL);
  CSize bmSize;

  // Set Up HSB
  memDC.CreateCompatibleDC(&dc);
  LoadMappedBitmap(m_HsbBitmap, IDB_BITMAP_HSB, bmSize);
  hsbWidth = bmSize.cx;
  hsbHeight = bmSize.cy;

  hsbRect.InflateRect(-5, -5);
  hsbRect.top += 20;
  hsbRect.left += 10;

  m_Centre = CPoint(RADIUS, RADIUS);
  m_Centre += CPoint(hsbRect.left, hsbRect.top);

  brightRect = CRect(hsbRect.left + hsbWidth + 20, hsbRect.top, hsbRect.left + hsbWidth + 20 + 20, hsbRect.top + hsbHeight);
  CreateBrightDIB();
  CalcRects();
  SetDIBPalette();

  // Set Up RGB
  LoadMappedBitmap(m_RgbBitmap, IDB_BITMAP_RGB, bmSize);
  rgbWidth = bmSize.cx;
  rgbHeight = bmSize.cy;

  rgbRect.InflateRect(-5, -5);
  rgbRect.top += 10;
  rgbRect.left -= 3;
  CPoint pt = CPoint(rgbRect.left, rgbRect.top);

  Top += pt;
  Left += pt;
  Right += pt;
  Vertex += pt;

  RedLen = Distance(Vertex, Top);
  GreenLen = Distance(Vertex, Left);
  BlueLen = Distance(Vertex, Right);

  CalcSlopes();
  CalcCuboid();

  SetSpinVals();
  SetEditVals();

  m_bInitOver = TRUE;
  return TRUE;
}

void CFancyColorDlg::DrawMarkers(CDC* pDC)
{
  if (m_CurrentRect.Width())
  {
    CPen* oldPen = 0;
    CBrush* oldBrush = 0;
    int oldMode = 0;
    CRect cr = m_CurrentRect;

    oldPen = (CPen*)pDC->SelectStockObject(WHITE_PEN);
    oldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
    oldMode = pDC->SetROP2(R2_XORPEN);

    pDC->Rectangle(&cr);
    CPen pen;
    pen.CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    pDC->SelectObject(&pen);
    pDC->Rectangle(&brightMark);

    pDC->SelectObject(oldPen);
    pDC->SelectObject(oldBrush);
    pDC->SetROP2(oldMode);
    pen.DeleteObject();
  }
}

BOOL CFancyColorDlg::InCircle(CPoint pt)
{
  return Distance(pt, m_Centre) <= RADIUS;
}

BOOL CFancyColorDlg::InBright(CPoint pt)
{
  return brightRect.PtInRect(pt);
}

void CFancyColorDlg::TrackPoint(CPoint pt)
{
  if (m_nMouseIn == IN_CIRCLE)
  {
    CClientDC dc(this);
    DrawMarkers(&dc);

    hsvColor.h = (int)RAD2DEG(AngleFromPoint(pt, m_Centre));
    if (hsvColor.h < 0)
    {
      hsvColor.h += 360;
    }
    hsvColor.s = (int)SCALETOMAX(Distance(pt, m_Centre));
    if (hsvColor.s > 255) hsvColor.s = 255;

    SetDIBPalette();
    CalcRects();


    InvalidateRect(&brightRect, FALSE);

    DrawMarkers(&dc);

    color = hsvColor.toRGB();
    SetEditVals();
    DrawLines(&dc);
    CalcCuboid();
    DrawRGB(&dc);

  }
  else if (m_nMouseIn == IN_BRIGHT)
  {
    double d = brightRect.bottom - pt.y;
    d *= 255;
    d /= brightRect.Height();
    if (d < 0) d = 0;
    if (d > 255) d = 255;
    CClientDC dc(this);
    DrawMarkers(&dc);
    hsvColor.v = (int)d;
    CalcRects();
    DrawMarkers(&dc);
    color = hsvColor.toRGB();
    SetEditVals();
    DrawLines(&dc);
    CalcCuboid();
    DrawRGB(&dc);
  }
}

void CFancyColorDlg::CreateBrightDIB()
{
  CDIB& d = m_BrightDIB;
  d.Create(brightRect.Width(), brightRect.Height(), 8);
  int i;
  for (i = 0; i < d.Height(); i++)
    memset(d.GetLinePtr(i), i, d.Width());
}

void CFancyColorDlg::SetDIBPalette()
{
  BYTE palette[768];
  HSVType h = hsvColor;
  double d = 255.0 / brightRect.Height();
  BYTE* p = palette;
  int i;
  for (i = brightRect.Height() - 1; i >= 0; i--, p += 3)
  {
    h.v = (int)((double)i * d);
    RGBType rgb = h.toRGB();
    p[0] = (BYTE)rgb.r;
    p[1] = (BYTE)rgb.g;
    p[2] = (BYTE)rgb.b;
  }

  m_BrightDIB.SetPalette(palette);
}

void CFancyColorDlg::CalcRects()
{
  CPoint pt = PtFromAngle(hsvColor.h, hsvColor.s, m_Centre);
  m_CurrentRect = CRect(pt.x - RECT_WIDTH, pt.y - RECT_WIDTH, pt.x + RECT_WIDTH, pt.y + RECT_WIDTH);

  int y = (int)(((double)hsvColor.v / 255) * brightRect.Height());
  y = brightRect.bottom - y;
  brightMark = CRect(brightRect.left - 2, y - 4, brightRect.right + 2, y + 4);
}

void CFancyColorDlg::DrawHSB(CDC* pDC)
{
  if (pDC && m_HsbBitmap.Bitmap() != 0)
  {
    m_HsbBitmap.Draw(pDC->GetSafeHdc(), hsbRect.left, hsbRect.top, hsbWidth, hsbHeight, 0, 0);
    m_BrightDIB.BitBlt(pDC->m_hDC, brightRect.left, brightRect.top, brightRect.Width(), brightRect.Height(), 0, 0);
    DrawMarkers(pDC);
  }
}

void CFancyColorDlg::DrawRGB(CDC* pDC)
{
  if (pDC && m_RgbBitmap.Bitmap() != 0)
  {
    m_RgbBitmap.Draw(pDC->GetSafeHdc(), rgbRect.left, rgbRect.top, rgbWidth, rgbHeight, 0, 0);
    DrawLines(pDC);
  }
}

void CFancyColorDlg::DrawLines(CDC *pDC)
{
  CPoint pt[3];
  pt[0] = PointOnLine(Vertex, Top, (color.r*RedLen) / 255, RedLen);
  pt[1] = PointOnLine(Vertex, Left, (color.g*GreenLen) / 255, GreenLen);
  pt[2] = PointOnLine(Vertex, Right, (color.b*BlueLen) / 255, BlueLen);
  //COLORREF col = RGB(255, 255, 255);
  CRect cr;
  for (int i = 0; i < 3; i++)
  {
    cr = CRect(pt[i].x - RECT_WIDTH, pt[i].y - RECT_WIDTH, pt[i].x + RECT_WIDTH, pt[i].y + RECT_WIDTH);
    rects[i] = cr;
    DrawXorRect(pDC, cr);
  }
  CPen *oldPen;
  int oldMode;
  oldPen = (CPen *)pDC->SelectStockObject(WHITE_PEN);
  oldMode = pDC->SetROP2(R2_XORPEN);
  /*
  Draw the following lines :

    1 -2
    2 -3
    3 - 4
    4- 5
    5 -2
    5 - 6
    6-7
    7-4
  */
  pDC->MoveTo(m_Cuboid[1]);
  pDC->LineTo(m_Cuboid[2]);
  pDC->LineTo(m_Cuboid[3]);
  pDC->LineTo(m_Cuboid[4]);
  pDC->LineTo(m_Cuboid[5]);
  pDC->LineTo(m_Cuboid[2]);

  pDC->MoveTo(m_Cuboid[5]);
  pDC->LineTo(m_Cuboid[6]);
  pDC->LineTo(m_Cuboid[7]);
  pDC->LineTo(m_Cuboid[4]);

  pDC->MoveTo(m_Cuboid[1]);
  pDC->LineTo(m_Cuboid[6]);

  pDC->SelectObject(oldPen);
  pDC->SetROP2(oldMode);

  DrawFilledColor(pDC, NewColorRect, color.color());
}

void CFancyColorDlg::DrawXorRect(CDC* pDC, CRect& cr)
{
  CPen pen(PS_SOLID, 1, RGB(255, 255, 255));
  CPen* oldPen = (CPen*)pDC->SelectObject(&pen);
  CBrush* oldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
  int oldMode = pDC->SetROP2(R2_XORPEN);
  pDC->Rectangle(&cr);
  pDC->SetROP2(oldMode);
  pDC->SelectObject(oldPen);
  pDC->SelectObject(oldBrush);
  pen.DeleteObject();
}

void CFancyColorDlg::CalcSlopes()
{
  lines[RED].slope = Slope(Top, Vertex);
  lines[GREEN].slope = Slope(Left, Vertex);
  lines[BLUE].slope = Slope(Right, Vertex);
  for (int i = 0; i < 3; i++)
  {
    lines[i].x = Vertex.x;
    lines[i].y = Vertex.y;
    lines[i].c = FindC(lines[i]);
  }
}

/*
  Cuboid points
   0 = vertex
   1 = Red Axis
   2 = Red Green Intersection
   3 = Green Axis
   4 = Blue Green Intersection
   5 = Blue Green Red Intersection
   6 = Red Blue Intersection
   7 = Blue Axis

  Draw the following lines :

  1 -2
  2 -3
  3 - 4
  4- 5
  5 -2
  5 - 6
  6-7
  7-4
*/

void CFancyColorDlg::CalcCuboid()
{
  double rLen = (double)(color.r * RedLen) / 255;
  double gLen = (double)(color.g * GreenLen) / 255;
  double bLen = (double)(color.b * BlueLen) / 255;

  LineDesc l[12];

  m_Cuboid[0] = Vertex;
  m_Cuboid[1] = PointOnLine(Vertex, Top, (int)rLen, RedLen);
  m_Cuboid[3] = PointOnLine(Vertex, Left, (int)gLen, GreenLen);
  m_Cuboid[7] = PointOnLine(Vertex, Right, (int)bLen, BlueLen);

  l[0] = lines[RED];
  l[1] = lines[GREEN];
  l[2] = lines[BLUE];

  l[3].slope = lines[GREEN].slope;
  l[3].x = m_Cuboid[1].x;
  l[3].y = m_Cuboid[1].y;
  l[3].c = FindC(l[3]);

  l[4].slope = lines[RED].slope;
  l[4].x = m_Cuboid[3].x;
  l[4].y = m_Cuboid[3].y;
  l[4].c = FindC(l[4]);

  l[5].slope = lines[BLUE].slope;
  l[5].x = m_Cuboid[3].x;
  l[5].y = m_Cuboid[3].y;
  l[5].c = FindC(l[5]);

  l[6].slope = lines[GREEN].slope;
  l[6].x = m_Cuboid[7].x;
  l[6].y = m_Cuboid[7].y;
  l[6].c = FindC(l[6]);

  l[10].slope = lines[BLUE].slope;
  l[10].x = m_Cuboid[1].x;
  l[10].y = m_Cuboid[1].y;
  l[10].c = FindC(l[10]);

  l[11].slope = lines[RED].slope;
  l[11].x = m_Cuboid[7].x;
  l[11].y = m_Cuboid[7].y;
  l[11].c = FindC(l[11]);

  m_Cuboid[2] = Intersection(l[3], l[4]);
  m_Cuboid[4] = Intersection(l[5], l[6]);
  m_Cuboid[6] = Intersection(l[10], l[11]);

  l[7].slope = lines[RED].slope;
  l[7].x = m_Cuboid[4].x;
  l[7].y = m_Cuboid[4].y;
  l[7].c = FindC(l[7]);

  l[8].slope = lines[BLUE].slope;
  l[8].x = m_Cuboid[2].x;
  l[8].y = m_Cuboid[2].y;
  l[8].c = FindC(l[8]);

  m_Cuboid[5] = Intersection(l[7], l[8]);
}

void CFancyColorDlg::SetSpinVals()
{
  ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RED))->SetRange(0, 255);
  ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_GREEN))->SetRange(0, 255);
  ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_BLUE))->SetRange(0, 255);

  ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_HUE))->SetRange(0, 360);
  ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_SAT))->SetRange(0, 255);
  ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_VAL))->SetRange(0, 255);
}

void CFancyColorDlg::SetEditVals()
{
  ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_RED))->SetPos(color.r);
  ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_GREEN))->SetPos(color.g);
  ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_BLUE))->SetPos(color.b);

  ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_HUE))->SetPos(hsvColor.h);
  ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_SAT))->SetPos(hsvColor.s);
  ((CSpinButtonCtrl*)GetDlgItem(IDC_SPIN_VAL))->SetPos(hsvColor.v);
}

void CFancyColorDlg::OnChangeEditBlue()
{
  int b = GetDlgItemInt(IDC_EDIT_BLUE);
  if (b != color.b && m_bInitOver)
  {
    color.b = b;
    if (color.b < 0) color.b = 0;
    if (color.b > 255) color.b = 255;
    hsvColor = color.toHSV();
    DrawAll();
  }
}

void CFancyColorDlg::OnChangeEditGreen()
{
  int g = GetDlgItemInt(IDC_EDIT_GREEN);
  if (g != color.g && m_bInitOver)
  {
    color.g = g;
    if (color.g < 0) color.g = 0;
    if (color.g > 255) color.g = 255;
    hsvColor = color.toHSV();
    DrawAll();
  }
}

void CFancyColorDlg::OnChangeEditRed()
{
  int r = GetDlgItemInt(IDC_EDIT_RED);
  if (r != color.r && m_bInitOver)
  {
    color.r = r;
    if (color.r < 0) color.r = 0;
    if (color.r > 255) color.r = 255;
    hsvColor = color.toHSV();
    DrawAll();
  }
}

void CFancyColorDlg::OnChangeEditHue()
{
  int h = GetDlgItemInt(IDC_EDIT_HUE);
  if (h != hsvColor.h && m_bInitOver)
  {
    hsvColor.h = h;
    if (hsvColor.h < 0) hsvColor.h = 0;
    if (hsvColor.h > 359) hsvColor.h = 359;
    color = hsvColor.toRGB();
    DrawAll();
  }
}

void CFancyColorDlg::OnChangeEditSat()
{
  int s = GetDlgItemInt(IDC_EDIT_SAT);
  if (s != hsvColor.s && m_bInitOver)
  {
    hsvColor.s = s;
    if (hsvColor.s < 0) hsvColor.s = 0;
    if (hsvColor.s > 255) hsvColor.s = 255;
    color = hsvColor.toRGB();
    DrawAll();
  }
}

void CFancyColorDlg::OnChangeEditVal()
{
  int v = GetDlgItemInt(IDC_EDIT_VAL);
  if (v != hsvColor.v && m_bInitOver)
  {
    hsvColor.v = v;
    if (hsvColor.v < 0) hsvColor.v = 0;
    if (hsvColor.v > 255) hsvColor.v = 255;
    color = hsvColor.toRGB();
    DrawAll();
  }
}

void CFancyColorDlg::DrawAll()
{
  if (m_bInitOver && !m_bInDrawAll)
  {
    CClientDC dc(this);
    DrawMarkers(&dc);
    DrawLines(&dc);
    m_bInDrawAll = TRUE;
    CalcCuboid();
    CalcRects();
    SetDIBPalette();
    DrawRGB(&dc);
    DrawHSB(&dc);
    SetEditVals();
    m_bInDrawAll = FALSE;
  }
}

void CFancyColorDlg::DrawFilledColor(CDC* pDC, CRect cr, COLORREF c)
{
  if (pDC)
  {
    pDC->FillSolidRect(&cr, c);
    pDC->Draw3dRect(&cr, RGB(0, 0, 0), RGB(0, 0, 0));
    cr.InflateRect(-1, -1);
    pDC->Draw3dRect(&cr, RGB(192, 192, 192), RGB(128, 128, 128));
  }
}

void CFancyColorDlg::LoadMappedBitmap(CRhinoDib& bitmap, UINT nIdResource, CSize& size)
{
  if (bitmap.LoadBmp(nIdResource))
  {
    size = CSize(bitmap.Width(), bitmap.Height());

    const RGBTRIPLE	source_color = { 192, 192, 192 };

    COLORREF clr = ::GetSysColor(COLOR_3DFACE);
    const RGBTRIPLE window_color = { GetBValue(clr), GetGValue(clr), GetRValue(clr) };

    unsigned char* bits = bitmap.FindDIBBits();
    if (bits)
    {
      const int pixel_size = bitmap.ColorDepth() > 24 ? 4 : 3;
      for (int y = 0; y < size.cy; y++)
      {
        unsigned char* row = bits + (y * bitmap.ScanWidth());
        for (int x = 0; x < size.cx; x++)
        {
          if (source_color.rgbtRed == row[(x * pixel_size) + 2] &&
            source_color.rgbtGreen == row[(x * pixel_size) + 1] &&
            source_color.rgbtBlue == row[(x * pixel_size) + 0]
            )
          {
            row[(x * pixel_size) + 2] = window_color.rgbtRed;
            row[(x * pixel_size) + 1] = window_color.rgbtGreen;
            row[(x * pixel_size) + 0] = window_color.rgbtBlue;
          }
        }
      }
      // bitmap.CopyToClipboard(nullptr);
    }
  }
}

void CFancyColorDlg::OnSysColorChange()
{
  CSize size;
  LoadMappedBitmap(m_HsbBitmap, IDB_BITMAP_HSB, size);
  LoadMappedBitmap(m_RgbBitmap, IDB_BITMAP_RGB, size);
}