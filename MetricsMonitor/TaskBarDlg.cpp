// TaskBarDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MetricsMonitor.h"
#include "TaskBarDlg.h"
#include "afxdialogex.h"
#include "MetricsMonitorDlg.h"
#include "WindowsSettingHelper.h"
#include "WIC.h"
#include "Nullable.hpp"
#include "DrawCommonFactory.h"
#include "WindowsWebExperienceDetector.h"
#include "TaskbarHelper.h"
#include "DarkModeHelper.h"
#include "LocalizedExtras.h"
#include "OptionsDlg.h"

namespace
{
    constexpr UINT ID_TB_TIP_OPACITY_BASE = 0x7750; // 10 steps: 10, 20, ..., 90, 100
    constexpr int kTbTipOpacitySteps[10] = { 10, 20, 30, 40, 50, 60, 70, 80, 90, 100 };
    constexpr UINT ID_TB_BACK_OPACITY_BASE = 0x7760; // 11 steps: 0, 10, ..., 100
    constexpr int kTbBackOpacitySteps[11] = { 0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100 };

    static CString TrimRightSpaces(CString s)
    {
        s.TrimRight(L" \t");
        return s;
    }

    static bool SplitValueAndUnit(const CString& fullText, CString& outNum, CString& outUnit)
    {
        if (!theApp.m_taskbar_data.separate_value_unit_with_space)
            return false;
        int idx = fullText.ReverseFind(L' ');
        if (idx <= 0 || idx + 1 >= fullText.GetLength())
            return false;
        outNum = fullText.Left(idx);
        outUnit = fullText.Mid(idx + 1);
        return true;
    }

    static int GetUnitGapPx(const CString& unit, int dpi)
    {
        auto S = [dpi](int v) { return ::MulDiv(v, dpi > 0 ? dpi : 96, 96); };
        if (unit == L"%")
            return S(2); // Keep '%' slightly closer to the number
        if (!unit.IsEmpty() && unit[0] == L'\x00B0')
            return S(1); // Compensate degree glyph left bearing so '°C' matches '%' and 'K/s'
        return S(3);     // Uniform balanced gap for K/s, M/s, MB/s, GHz, MB
    }

    static int MeasureValueWidthPx(CDC* pDC, CFont* pFont, const CString& fullText, int dpi)
    {
        if (!pDC)
            return 0;
        CFont* pOld = pFont ? pDC->SelectObject(pFont) : nullptr;
        CString numStr, unitStr;
        int w = 0;
        if (SplitValueAndUnit(fullText, numStr, unitStr))
            w = pDC->GetTextExtent(numStr).cx + GetUnitGapPx(unitStr, dpi) + pDC->GetTextExtent(unitStr).cx + ::MulDiv(1, dpi > 0 ? dpi : 96, 96);
        else
            w = pDC->GetTextExtent(fullText).cx;
        if (pOld)
            pDC->SelectObject(pOld);
        return w;
    }

    static void DrawValueFormatted(IDrawCommon& drawer, CDC* pMeasureDC, CFont* pFont, const CRect& rect_value,
        const CString& fullText, COLORREF text_color, IDrawCommon::Alignment align, bool vertical, int dpi)
    {
        CString numStr, unitStr;
        if (!pMeasureDC || !SplitValueAndUnit(fullText, numStr, unitStr))
        {
            drawer.DrawWindowText(rect_value, fullText, text_color, align);
            return;
        }
        auto S = [dpi](int v) { return ::MulDiv(v, dpi > 0 ? dpi : 96, 96); };
        CFont* pOld = pFont ? pMeasureDC->SelectObject(pFont) : nullptr;
        int numW = pMeasureDC->GetTextExtent(numStr).cx;
        int unitW = pMeasureDC->GetTextExtent(unitStr).cx;
        if (pOld)
            pMeasureDC->SelectObject(pOld);
        int gap = GetUnitGapPx(unitStr, dpi);
        if (vertical)
        {
            int totalW = numW + gap + unitW;
            int startX = rect_value.left + (rect_value.Width() - totalW) / 2;
            CRect rcNum(startX, rect_value.top, (std::min)(static_cast<int>(rect_value.right), startX + numW + S(1)), rect_value.bottom);
            CRect rcUnit(startX + numW + gap, rect_value.top, (std::min)(static_cast<int>(rect_value.right), startX + totalW + S(2)), rect_value.bottom);
            drawer.DrawWindowText(rcNum, numStr, text_color, IDrawCommon::Alignment::LEFT);
            drawer.DrawWindowText(rcUnit, unitStr, text_color, IDrawCommon::Alignment::LEFT);
        }
        else if (align == IDrawCommon::Alignment::RIGHT)
        {
            CRect rcUnit((std::max)(static_cast<int>(rect_value.left), static_cast<int>(rect_value.right) - unitW - S(2)),
                rect_value.top, rect_value.right, rect_value.bottom);
            int numRight = (std::max)(static_cast<int>(rect_value.left), static_cast<int>(rect_value.right) - unitW - gap);
            CRect rcNum(rect_value.left, rect_value.top, numRight, rect_value.bottom);
            drawer.DrawWindowText(rcNum, numStr, text_color, IDrawCommon::Alignment::RIGHT);
            drawer.DrawWindowText(rcUnit, unitStr, text_color, IDrawCommon::Alignment::RIGHT);
        }
        else
        {
            CRect rcNum(rect_value.left, rect_value.top, (std::min)(static_cast<int>(rect_value.right), static_cast<int>(rect_value.left) + numW + S(1)), rect_value.bottom);
            CRect rcUnit((std::min)(static_cast<int>(rect_value.right), static_cast<int>(rect_value.left) + numW + gap),
                rect_value.top, rect_value.right, rect_value.bottom);
            drawer.DrawWindowText(rcNum, numStr, text_color, IDrawCommon::Alignment::LEFT);
            drawer.DrawWindowText(rcUnit, unitStr, text_color, IDrawCommon::Alignment::LEFT);
        }
    }
}

#ifdef DEBUG
// Capture DX debug messages
#include "dxgi1_3.h"
#include "DXProgrammableCapture.h"
#endif

// CTaskBarDlg dialog

IMPLEMENT_DYNAMIC(CTaskBarDlg, CDialogEx)

CTaskBarDlg::CTaskBarDlg(CWnd* pParent /*=NULL*/)
    : CDialogEx(IDD_TASK_BAR_DIALOG, pParent)
{
}

CTaskBarDlg::~CTaskBarDlg()
{
    for (auto iter = m_map_history_data.begin(); iter != m_map_history_data.end(); ++iter)
    {
        iter->second.clear();
    }
}

void CTaskBarDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CTaskBarDlg, CDialogEx)
    ON_WM_RBUTTONDOWN()
    ON_WM_RBUTTONUP()
    ON_WM_CONTEXTMENU()
    ON_WM_NCHITTEST()
    ON_WM_INITMENU()
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONDBLCLK()
    ON_WM_TIMER()
    ON_WM_PAINT()
    ON_WM_CLOSE()
    ON_WM_LBUTTONUP()
    ON_MESSAGE(WM_EXITMENULOOP, &CTaskBarDlg::OnExitmenuloop)
    ON_MESSAGE(WM_TABLET_QUERYSYSTEMGESTURESTATUS, &CTaskBarDlg::OnTabletQuerysystemgesturestatus)
    ON_WM_MOUSEWHEEL()
END_MESSAGE_MAP()

// CTaskBarDlg message handlers

void CTaskBarDlg::ShowInfo(CDC* pDC)
{
    HWND current_hwnd = this->GetSafeHwnd();
    if (current_hwnd == NULL || !IsWindow(this->GetSafeHwnd()))
        return;
    if (m_rect.IsRectEmpty() || m_rect.IsRectNull())
        return;
    if (m_supported_render_enums.IsD2D1Enabled())
    {
        auto last_update_layered_window_error =
            theApp.m_taskbar_data.update_layered_window_error_code;
        if (last_update_layered_window_error)
        {
            m_supported_render_enums.DisableD2D1();
            if (!m_supported_render_enums.IsD2D1WithDCompositionEnabled())
            {
                m_supported_render_enums.EnableDefaultOnly();
                LogWin32ApiErrorMessage(last_update_layered_window_error);
                CString error_info{};
                error_info.Format(
                    _T("Call UpdateLayeredWindowIndirect failed. Use GDI render instead. Error code = %ld."),
                    last_update_layered_window_error);
                CCommon::WriteLog(error_info, theApp.m_log_path.c_str());
                // Disable D2D
                theApp.m_taskbar_data.disable_d2d = true;
                // Display error message
                CCommon::MessageBoxDark(NULL, CCommon::LoadText(IDS_UPDATE_TASKBARDLG_FAILED_TIP), APP_NAME, MB_OK | MB_ICONWARNING);
            }
        }
    }
    auto render_type = m_supported_render_enums.GetAutoFitEnum();
    CRect draw_rect{m_rect}; // Drawing rectangle area
    draw_rect.MoveToXY(0, 0);

#ifdef DEBUG
    Microsoft::WRL::ComPtr<IDXGraphicsAnalysis> p_dxgi_analysis{};
#endif
    // Initialize DrawBuffer and DrawCommon stack memory
    AllInvolvedDrawCommonObjectsStorage all_involved_draw_common_objects{};
    IDrawCommon* draw_common_interface{nullptr};
    std::tie(std::ignore, draw_common_interface) =
        GetInterfaceFromAllInvolvedDrawCommonObjects(
            all_involved_draw_common_objects,
            render_type,
            {{DrawCommonHelper::RenderType::DEFAULT,
              [&](IDrawBuffer* p_draw_buffer_interface, IDrawCommon* p_draw_common_interface)
              {
                  auto p_draw_buffer = static_cast<CDrawDoubleBuffer*>(p_draw_buffer_interface);
                  auto p_draw_common = static_cast<CDrawCommon*>(p_draw_common_interface);

                  // Must be constructed before drawing objects
                  EmplaceAt(p_draw_buffer, pDC, draw_rect);
                  // Construct drawing object here
                  EmplaceAt(p_draw_common);
                  p_draw_common->Create(p_draw_buffer->GetMemDC(), nullptr);
                  if (theApp.m_taskbar_data.IsTaskbarTransparent())
                  {
                      // Use a neutral color-key so GDI ClearType never tints white/colored text with a bright back_color
                      COLORREF txtClr = theApp.m_taskbar_data.text_colors.empty() ? RGB(255, 255, 255) : theApp.m_taskbar_data.text_colors.begin()->second.label;
                      int txtLum = (GetRValue(txtClr) + GetGValue(txtClr) + GetBValue(txtClr)) / 3;
                      COLORREF keyClr = (txtLum < 24) ? RGB(254, 254, 254) : RGB(1, 1, 1);
                      p_draw_common->FillRect(draw_rect, keyClr);
                      p_draw_common->SetFont(&m_font);
                      p_draw_common->SetBackColor(keyClr);
                  }
                  else
                  {
                      p_draw_common->FillRect(draw_rect, theApp.m_taskbar_data.back_color); // Fill background color
                      p_draw_common->SetFont(&m_font);
                      p_draw_common->SetBackColor(theApp.m_taskbar_data.back_color);
                  }
              }},
             {DrawCommonHelper::RenderType::D2D1_WITH_DCOMPOSITION,
              [&](IDrawBuffer* p_draw_buffer_interface, IDrawCommon* p_draw_common_interface)
              {
                  auto p_draw_buffer = static_cast<CTaskBarDlgDrawBufferUseDComposition*>(p_draw_buffer_interface);
                  auto p_draw_common = static_cast<CTaskBarDlgDrawCommon*>(p_draw_common_interface);

                  auto& ref_d2d1_app_support = theApp.m_d2d_taskbar_draw_common_support.Get();
                  m_d2d1_device_context_support.Get().SetWorkingDevice(
                      ref_d2d1_app_support.GetDCompositionDevice(),
                      ref_d2d1_app_support.GetD3D10Device1(),
                      m_hWnd);
                  // Unlike above, construct DrawCommon before Buffer here
                  // Construct drawing object here
                  EmplaceAt(p_draw_common);
                  D2D1_SIZE_U d2d_size;
                  d2d_size.width = draw_rect.Width();
                  d2d_size.height = draw_rect.Height();
                  p_draw_common->Create(
                      this->m_taskbar_draw_common_window_support.Get(),
                      this->m_d2d1_device_context_support.Get(),
                      d2d_size);
                  // Enable for transparent mode or translucent solid background colors (0..99%); alpha=1 preserves hit testing
                  if (theApp.m_taskbar_data.IsTaskbarTransparent())
                  {
                      p_draw_common->FillRect(draw_rect, 0x00000000, 1);
                      p_draw_common->SetBackColor(theApp.m_taskbar_data.back_color, 1);
                  }
                  else
                  {
                      int bgPct = (std::max)(0, (std::min)(100, theApp.m_taskbar_data.back_opacity));
                      BYTE bgAlpha = (bgPct <= 0) ? 1 : static_cast<BYTE>(std::lround(static_cast<double>(bgPct) * 255.0 / 100.0));
                      p_draw_common->FillRect(draw_rect, theApp.m_taskbar_data.back_color, bgAlpha);
                      p_draw_common->SetBackColor(theApp.m_taskbar_data.back_color, bgAlpha);
                  }
                  p_draw_common->SetFont(&m_font);
                  // Construct buffer
                  EmplaceAt(p_draw_buffer, this->m_d2d1_device_context_support.Get());
              }},
             {DrawCommonHelper::RenderType::D2D1,
              [&](IDrawBuffer* p_draw_buffer_interface, IDrawCommon* p_draw_common_interface)
              {
                  auto p_draw_buffer = static_cast<CTaskBarDlgDrawBuffer*>(p_draw_buffer_interface);
                  auto p_draw_common = static_cast<CTaskBarDlgDrawCommon*>(p_draw_common_interface);

                  auto& ref_d2d1_app_support = theApp.m_d2d_taskbar_draw_common_support.Get();
                  m_d2d1_device_context_support.Get().SetWorkingDevice(ref_d2d1_app_support.GetD3D10Device1());
                  // Unlike above, construct DrawCommon before Buffer here
                  // Construct drawing object here
                  EmplaceAt(p_draw_common);
                  D2D1_SIZE_U d2d_size;
                  d2d_size.width = draw_rect.Width();
                  d2d_size.height = draw_rect.Height();
                  p_draw_common->Create(
                      this->m_taskbar_draw_common_window_support.Get(),
                      this->m_d2d1_device_context_support.Get(),
                      d2d_size);
                  // Enable for transparent mode or translucent solid background colors (0..99%); alpha=1 preserves hit testing
                  if (theApp.m_taskbar_data.IsTaskbarTransparent())
                  {
                      p_draw_common->FillRect(draw_rect, 0x00000000, 1);
                      p_draw_common->SetBackColor(theApp.m_taskbar_data.back_color, 1);
                  }
                  else
                  {
                      int bgPct = (std::max)(0, (std::min)(100, theApp.m_taskbar_data.back_opacity));
                      BYTE bgAlpha = (bgPct <= 0) ? 1 : static_cast<BYTE>(std::lround(static_cast<double>(bgPct) * 255.0 / 100.0));
                      p_draw_common->FillRect(draw_rect, theApp.m_taskbar_data.back_color, bgAlpha);
                      p_draw_common->SetBackColor(theApp.m_taskbar_data.back_color, bgAlpha);
                  }
                  p_draw_common->SetFont(&m_font);
                  // Construct buffer
                  CSize draw_size{draw_rect.Width(), draw_rect.Height()};
                  EmplaceAt(p_draw_buffer,
                            this->m_taskbar_draw_common_window_support.Get(),
                            this->m_d2d1_device_context_support.Get(),
                            draw_size,
                            current_hwnd);

#ifdef DEBUG
                  DXGIGetDebugInterface1(0, IID_PPV_ARGS(&p_dxgi_analysis));
                  if (p_dxgi_analysis)
                  {
                      p_dxgi_analysis->BeginCapture();
                  }
#endif
              }}});
    IDrawCommon& draw = *draw_common_interface;
    // Draw taskbar item
    for (auto iter = m_item_widths.begin(); iter != m_item_widths.end(); ++iter)
    {
        CRect item_rect = m_item_rects[*iter];
        if (!item_rect.IsRectEmpty())
        {
            int col_lbl_w = (iter->col_label_width > 0) ? iter->col_label_width : iter->item_width.label_width;
            if (iter->IsPlugin())
                DrawPluginItem(draw, iter->PluginItem(), item_rect, col_lbl_w, iter->is_double_line);
            else
                DrawDisplayItem(draw, iter->ItemType(), item_rect, col_lbl_w, iter->is_double_line);
        }
    }

#ifdef DEBUG
    if (p_dxgi_analysis)
    {
        p_dxgi_analysis->EndCapture();
    }
#endif
}

void CTaskBarDlg::DrawDisplayItem(IDrawCommon& drawer, DisplayItem type, CRect rect, int label_width, bool vertical)
{
    //Set text color to draw
    COLORREF label_color{};
    COLORREF text_color{};
    if (theApp.m_taskbar_data.specify_each_item_color)
    {
        label_color = theApp.m_taskbar_data.text_colors[type].label;
        text_color = theApp.m_taskbar_data.text_colors[type].value;
    }
    else if (!theApp.m_taskbar_data.text_colors.empty())
    {
        label_color = theApp.m_taskbar_data.text_colors.begin()->second.label;
        text_color = theApp.m_taskbar_data.text_colors.begin()->second.label;
    }

    //Set rectangular regions for label and value
    CRect rect_label{ rect };
    CRect rect_value{ rect };
    if (!vertical)
    {
        int gap = (label_width > 0) ? DPI(3) : 0;
        rect_label.right = rect_label.left + label_width;
        rect_value.left = min(rect_value.right, rect_label.right + gap);
    }
    else if (label_width != 0)
    {
        rect_label.bottom = rect_label.top + (rect_label.Height() / 2);
        rect_value.top = rect_label.bottom;
    }

    // Draw status bar
    if (type == TDI_CPU || type == TDI_MEMORY || type == TDI_GPU_USAGE || type == TDI_CPU_TEMP
        || type == TDI_GPU_TEMP || type == TDI_HDD_TEMP || type == TDI_MAIN_BOARD_TEMP || type == TDI_HDD_USAGE
        || type == TDI_UP || type == TDI_DOWN || type == TDI_TOTAL_SPEED/* ||type==TDI_CPU_FREQ*/)
    {
        int figure_value{};
        switch (type)
        {
        case TDI_CPU:
            figure_value = theApp.m_cpu_usage;
            break;
        case TDI_MEMORY:
            figure_value = theApp.m_memory_usage;
            break;
        case TDI_GPU_USAGE:
            figure_value = theApp.m_gpu_usage;
            break;
        case TDI_CPU_TEMP:
            figure_value = theApp.m_cpu_temperature;
            break;
        case TDI_GPU_TEMP:
            figure_value = theApp.m_gpu_temperature;
            break;
        case TDI_HDD_TEMP:
            figure_value = theApp.m_hdd_temperature;
            break;
        case TDI_MAIN_BOARD_TEMP:
            figure_value = theApp.m_main_board_temperature;
            break;
        case TDI_HDD_USAGE:
            figure_value = theApp.m_hdd_usage;
            break;
        //case TDI_CPU_FREQ:
        //    figure_value = theApp.m_cpu_freq;
        //    break;
        case TDI_UP:
            figure_value = CalculateNetspeedPercent(theApp.m_out_speed);
            break;
        case TDI_DOWN:
            figure_value = CalculateNetspeedPercent(theApp.m_in_speed);
            break;
        case TDI_TOTAL_SPEED:
            figure_value = CalculateNetspeedPercent(theApp.m_in_speed + theApp.m_out_speed);
            break;
        default:
            break;
        }

        if ((type != TDI_UP && type != TDI_DOWN && type != TDI_TOTAL_SPEED) && theApp.m_taskbar_data.show_status_bar
            || (type == TDI_UP || type == TDI_DOWN || type == TDI_TOTAL_SPEED) && theApp.m_taskbar_data.show_netspeed_figure)
        {
            if (theApp.m_taskbar_data.cm_graph_type)
            {
                AddHisToList(type, figure_value);
                TryDrawGraph(drawer, rect, type);
            }
            else
            {
                TryDrawStatusBar(drawer, rect, figure_value);
            }
        }
    }

    //Draw label (trimmed so trailing spaces never double-up with label_value_gap)
    if (label_width > 0)
    {
        CString str_label = TrimRightSpaces(theApp.m_taskbar_data.disp_str.GetConst(type).c_str());
        drawer.DrawWindowText(rect_label, str_label, label_color, (vertical ? IDrawCommon::Alignment::CENTER : IDrawCommon::Alignment::LEFT));
    }

    //Draw value with standardized tight unit spacing
    IDrawCommon::Alignment value_alignment{ theApp.m_taskbar_data.value_right_align ? IDrawCommon::Alignment::RIGHT : IDrawCommon::Alignment::LEFT };      //Value alignment
    if (vertical)
        value_alignment = IDrawCommon::Alignment::CENTER;
    CString str_value = CommonDisplayItem(type).GetItemValueText(false);
    DrawValueFormatted(drawer, m_pDC, &m_font, rect_value, str_value, text_color, value_alignment, vertical, GetDPI());
}

void CTaskBarDlg::DrawPluginItem(IDrawCommon& drawer, IPluginItem* item, CRect rect, int label_width, bool vertical)
{
    if (item == nullptr)
        return;

    //Draw resource usage graph
    ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(item);
    if (theApp.m_taskbar_data.show_status_bar && plugin != nullptr && plugin->GetAPIVersion() >= 6)
    {
        if (item->IsDrawResourceUsageGraph())
        {
             int figure_value = item->GetResourceUsageGraphValue() * 100;
            //Horizontal scrolling chart
            if (theApp.m_taskbar_data.cm_graph_type)
            {
                AddHisToList(item, figure_value);
                TryDrawGraph(drawer, rect, item);
            }
            //Bar chart
            else
            {
                TryDrawStatusBar(drawer, rect, figure_value);
            }
        }
    }

    //Set text color to draw
    COLORREF label_text_color{};
    COLORREF value_text_color{};
    if (theApp.m_taskbar_data.specify_each_item_color)
    {
        label_text_color = theApp.m_taskbar_data.text_colors[item].label;
        value_text_color = theApp.m_taskbar_data.text_colors[item].value;
    }
    else if (!theApp.m_taskbar_data.text_colors.empty())
    {
        label_text_color = theApp.m_taskbar_data.text_colors.begin()->second.label;
        value_text_color = theApp.m_taskbar_data.text_colors.begin()->second.label;
    }

    if (plugin != nullptr && plugin->GetAPIVersion() >= 2)
    {
        plugin->OnExtenedInfo(ITMPlugin::EI_DRAW_TASKBAR_WND, L"1");
    }
    if (item->IsCustomDraw())
    {
        //Determine dark or light mode from background color luminance
        const COLORREF& bk{ theApp.m_taskbar_data.back_color };
        int background_brightness{ (GetRValue(bk) + GetGValue(bk) + GetBValue(bk)) / 3 };
        //Self-drawn by plugin
        if (plugin != nullptr && plugin->GetAPIVersion() >= 2)
        {
            plugin->OnExtenedInfo(ITMPlugin::EI_LABEL_TEXT_COLOR, std::to_wstring(label_text_color).c_str());
            plugin->OnExtenedInfo(ITMPlugin::EI_VALUE_TEXT_COLOR, std::to_wstring(value_text_color).c_str());
        }
        drawer.SetTextColor(value_text_color);
        //Requires rtti
        if (typeid(drawer) == typeid(CDrawCommon))
        {
            auto* p_dc = static_cast<CDrawCommon&>(drawer).GetDC();
            item->DrawItem(p_dc->GetSafeHdc(), rect.left, rect.top, rect.Width(), rect.Height(), background_brightness < 128);
            p_dc->SelectObject(&m_font);
        }
        else if (typeid(drawer) == typeid(CTaskBarDlgDrawCommon))
        {
            auto& ref_d2d1_drawer = static_cast<CTaskBarDlgDrawCommon&>(drawer);
            ref_d2d1_drawer.ExecuteGdiOperation(rect,
                [item, rect, background_brightness](HDC gdi_dc)
                { item->DrawItem(gdi_dc,
                    rect.left,
                    rect.top,
                    rect.Width(),
                    rect.Height(),
                    background_brightness < 128); });
        }
        if (plugin != nullptr && plugin->GetAPIVersion() >= 8)
            item->DrawItemEx(&drawer, rect.left, rect.top, rect.Width(), rect.Height(), background_brightness < 128);
    }
    else
    {
        CRect rect_label, rect_value;
        rect_label = rect_value = rect;
        if (label_width > 0)
        {
            if (!vertical)
            {
                int gap = DPI(3);
                rect_label = rect_value = rect;
                rect_label.right = rect_label.left + label_width;
                rect_value.left = min(rect_value.right, rect_label.right + gap);
            }
            else
            {
                rect_label.bottom = rect_label.top + rect.Height() / 2;
                rect_value.top = rect_label.bottom;
            }
        }
        //Draw labels
        CString lable_text = TrimRightSpaces(theApp.m_taskbar_data.disp_str.GetConst(item).c_str());
        drawer.DrawWindowText(rect_label, lable_text, label_text_color, (vertical ? IDrawCommon::Alignment::CENTER : IDrawCommon::Alignment::LEFT));
        //Draw values
        IDrawCommon::Alignment value_alignment{ theApp.m_taskbar_data.value_right_align ? IDrawCommon::Alignment::RIGHT : IDrawCommon::Alignment::LEFT };      //Value alignment
        if (vertical)
            value_alignment = IDrawCommon::Alignment::CENTER;
        DrawValueFormatted(drawer, m_pDC, &m_font, rect_value, item->GetItemValueText(), value_text_color, value_alignment, vertical, GetDPI());
    }
}

void CTaskBarDlg::MoveWindow(CRect rect)
{
    if (IsWindow(GetSafeHwnd()))
    {
        ::MoveWindow(GetSafeHwnd(), rect.left, rect.top, rect.Width(), rect.Height(), TRUE);
    }
}

void CTaskBarDlg::DisableRenderFeatureIfNecessary(CSupportedRenderEnums& ref_supported_render_enums)
{
    bool is_transparent = theApp.m_taskbar_data.IsTaskbarTransparent();
    bool needs_alpha = is_transparent || (theApp.m_taskbar_data.back_opacity < 100);
    // Disable D2D if UpdateLayeredWindowIndirect fails
    if (theApp.m_taskbar_data.update_layered_window_error_code)
    {
        ref_supported_render_enums.DisableD2D1();
    }
    // Enable Default (MFC) if conditions are not met
    if (!needs_alpha || theApp.m_taskbar_data.auto_set_background_color || theApp.m_taskbar_data.disable_d2d)
    {
        ref_supported_render_enums.EnableDefaultOnly();
    }
}

void CTaskBarDlg::TryDrawStatusBar(IDrawCommon& drawer, const CRect& rect_bar, int usage_percent)
{
    //Clamp range
    if (usage_percent > 100)
        usage_percent = 100;
    if (usage_percent < 0)
        usage_percent = 0;
    COLORREF graph_color = theApp.m_taskbar_data.GetUsageGraphColor();
    CSize fill_size = CSize(rect_bar.Width() * usage_percent / 100, rect_bar.Height());
    CRect rect_fill(rect_bar.TopLeft(), fill_size);
    if (theApp.m_taskbar_data.show_graph_dashed_box)
        drawer.DrawRectOutLine(rect_bar, graph_color, 1, true);
    drawer.FillRect(rect_fill, graph_color);
}

bool CTaskBarDlg::AdjustWindowPos(bool force_adjust)
{
    if (this->GetSafeHwnd() == NULL || !IsWindow(this->GetSafeHwnd()))
        return false;

    if (m_is_width_changed)
        force_adjust = true;

    if (force_adjust)
        ResetTaskbarPos();

    ::GetWindowRect(m_hTaskbar, m_rcTaskbar);   //Get taskbar rectangle

    static bool last_taskbar_on_top_or_bottom;
    CheckTaskbarOnTopOrBottom();
    if (force_adjust || m_taskbar_on_top_or_bottom != last_taskbar_on_top_or_bottom)
    {
        CalculateWindowSize();
        last_taskbar_on_top_or_bottom = m_taskbar_on_top_or_bottom;
        force_adjust = true;
    }

    AdjustTaskbarWndPos(force_adjust);

    //If the window failed to embed into the taskbar and moved to an absolute position relative to the top-left corner of the screen, adjust its position
    if (m_connot_insert_to_task_bar)
    {
        CRect rc_parent;
        ::GetWindowRect(GetParentHwnd(), rc_parent);
        CRect rect{ m_rect };
        rect.MoveToXY(rect.left + rc_parent.left, rect.top + rc_parent.top);
        this->MoveWindow(rect);

        if (::GetForegroundWindow() == m_hTaskbar)   //When the window cannot be embedded in the taskbar, keep it topmost if focus is on the taskbar
        {
            SetWindowPos(&wndTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);         //Set always on top
        }
    }

    m_is_width_changed = false;     //Reset flag after adjusting window position
    return true;
}

void CTaskBarDlg::ApplyWindowTransparentColor()
{
#ifndef COMPILE_FOR_WINXP
    if (theApp.IsWindows11Taskbar())      //On Windows11, avoid pure black for background color to fix the issue where right-click menu cannot pop up in dark mode
    {
        if (theApp.m_taskbar_data.transparent_color == 0 && theApp.m_taskbar_data.back_color == 0)
        {
            theApp.m_taskbar_data.transparent_color = 1;
            theApp.m_taskbar_data.back_color = 1;
        }
    }
    bool is_transparent = theApp.m_taskbar_data.IsTaskbarTransparent();
    bool needs_alpha = (is_transparent && theApp.m_taksbar_transparent_color_enable)
        || (theApp.m_taskbar_data.back_opacity < 100 && !theApp.m_taskbar_data.auto_set_background_color);
    LONG oldExStyle = GetWindowLong(m_hWnd, GWL_EXSTYLE);
    if (needs_alpha)
    {
        auto render_type = m_supported_render_enums.GetAutoFitEnum();
        switch (render_type)
        {
            using namespace DrawCommonHelper;
        case RenderType::D2D1_WITH_DCOMPOSITION:
            // D2D rendering with DComposition compositing, no attributes set
            break;
        case RenderType::D2D1:
            // D2D rendering directly with alpha blending, only setting WS_EX_LAYERED
            SetWindowLong(m_hWnd, GWL_EXSTYLE, oldExStyle | WS_EX_LAYERED);
            break;
        case RenderType::DEFAULT:
            if (is_transparent)
            {
                // GDI fallback: color-key a neutral color (never back_color) so ClearType never fringes text with pink/purple/red
                COLORREF txtClr = theApp.m_taskbar_data.text_colors.empty() ? RGB(255, 255, 255) : theApp.m_taskbar_data.text_colors.begin()->second.label;
                int txtLum = (GetRValue(txtClr) + GetGValue(txtClr) + GetBValue(txtClr)) / 3;
                COLORREF keyClr = (txtLum < 24) ? RGB(254, 254, 254) : RGB(1, 1, 1);
                SetWindowLong(m_hWnd, GWL_EXSTYLE, oldExStyle | WS_EX_LAYERED);
                SetLayeredWindowAttributes(keyClr, 0, LWA_COLORKEY);
            }
            else
            {
                SetWindowLong(m_hWnd, GWL_EXSTYLE, oldExStyle & ~WS_EX_LAYERED);
            }
            break;
        }
    }
    else
    {
        SetWindowLong(m_hWnd, GWL_EXSTYLE, oldExStyle & ~WS_EX_LAYERED);
    }
    if (GetWindowLong(m_hWnd, GWL_EXSTYLE) != oldExStyle)
        ::SetWindowPos(m_hWnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
#endif // !COMPILE_FOR_WINXP
}

//bool CTaskBarDlg::IsTaskbarChanged()
//{
//    bool is_scendary_display;
//    static HWND last_taskbar_handle{};
//    HWND taskbar_handle = FindTaskbarHandle(is_scendary_display);
//    bool changed{ false };
//    if (last_taskbar_handle != taskbar_handle)
//    {
//        changed = true;
//        last_taskbar_handle = taskbar_handle;
//    }
//    return changed;
//}

void CTaskBarDlg::WidthChanged()
{
    m_is_width_changed = true;
}

const CRect& CTaskBarDlg::GetRectForDpiCheck() const
{
    return m_rcTaskbar;
}

UINT CTaskBarDlg::GetDPI() const
{
    return m_taskbar_dpi;
}

void CTaskBarDlg::SetDPI(UINT dpi)
{
    m_taskbar_dpi = dpi;
}

UINT CTaskBarDlg::DPI(UINT pixel) const
{
    return m_taskbar_dpi * pixel / 96;
}

int CTaskBarDlg::DPI(int pixel) const
{
    return static_cast<int>(m_taskbar_dpi) * pixel / 96;
}

LONG CTaskBarDlg::DPI(LONG pixel) const
{
    return static_cast<LONG>(m_taskbar_dpi) * pixel / 96;
}

void CTaskBarDlg::DPI(CRect& rect) const
{
    rect.left = DPI(rect.left);
    rect.right = DPI(rect.right);
    rect.top = DPI(rect.top);
    rect.bottom = DPI(rect.bottom);
}

CTaskBarDlg::ClassCheckWindowMonitorDPIAndHandle CTaskBarDlg::CheckWindowMonitorDPIAndHandle{};

UINT CTaskBarDlg::ClassCheckWindowMonitorDPIAndHandle::buffered_dpi_x{0};
UINT CTaskBarDlg::ClassCheckWindowMonitorDPIAndHandle::buffered_dpi_y{0};
UINT CTaskBarDlg::ClassCheckWindowMonitorDPIAndHandle::dpi_x{0};
UINT CTaskBarDlg::ClassCheckWindowMonitorDPIAndHandle::dpi_y{0};

HWND CTaskBarDlg::FindTaskbarHandle(bool& is_scendary_display)
{
    is_scendary_display = false;
    HWND hTaskbar = nullptr;
    //Show on secondary monitor
    if (theApp.m_taskbar_data.show_taskbar_wnd_in_secondary_display && CWindowsSettingHelper::IsTaskbarShowingInAllDisplays())
    {
        //Get taskbars on all secondary monitors
        std::vector<HWND> secondary_taskbars;
        CTaskbarHelper::GetAllSecondaryDisplayTaskbar(secondary_taskbars);
        if (!secondary_taskbars.empty())
        {
            int index = theApp.m_taskbar_data.secondary_display_index;
            if (index < 0)
                index = 0;
            if (index >= static_cast<int>(secondary_taskbars.size()))
                index = static_cast<int>(secondary_taskbars.size()) - 1;
            hTaskbar = secondary_taskbars[index];
            if (hTaskbar != nullptr)
                is_scendary_display = true;
        }
    }
    if (hTaskbar == nullptr)
        hTaskbar = ::FindWindow(_T("Shell_TrayWnd"), NULL);

    return hTaskbar;
}

CString CTaskBarDlg::GetMouseTipsInfo()
{
    // Organized paired tooltip matching the floating widget tooltip across all 21 languages.
    // Every row starts with "\u2022 " so DarkTooltipSubclassProc renders a crisp #60CDFF blue dot.
    CString tip_info;
    CString temp;

    // Network: Upload & Download live speeds + daily usage
    temp.Format(_T("\u2022 %s: %s/s  (%s)"), CCommon::LoadText(IDS_UPLOAD),
        CCommon::DataSizeToString(theApp.m_out_speed, theApp.m_taskbar_data),
        CCommon::KBytesToString(theApp.m_today_up_traffic / 1024u));
    tip_info += temp;

    temp.Format(_T("\r\n\u2022 %s: %s/s  (%s)"), CCommon::LoadText(IDS_DOWNLOAD),
        CCommon::DataSizeToString(theApp.m_in_speed, theApp.m_taskbar_data),
        CCommon::KBytesToString(theApp.m_today_down_traffic / 1024u));
    tip_info += temp;

    temp.Format(_T("\r\n\u2022 %s: %s"), CCommon::LoadText(IDS_TRAFFIC_USED_TODAY),
        CCommon::KBytesToString((theApp.m_today_up_traffic + theApp.m_today_down_traffic) / 1024u));
    tip_info += temp;

    // CPU: usage + freq + temperature
    temp.Format(_T("\r\n\u2022 %s: %d %%"), CCommon::LoadText(IDS_CPU_USAGE), theApp.m_cpu_usage);
    if (theApp.m_cpu_freq >= 0)
    {
        CString f;
        f.Format(_T("  |  %s"), CCommon::FreqToString(theApp.m_cpu_freq, theApp.m_taskbar_data));
        temp += f;
    }
#ifndef WITHOUT_TEMPERATURE
    if (theApp.m_cpu_temperature > 0)
    {
        CString t;
        t.Format(_T("  |  %s"), CCommon::TemperatureToString(theApp.m_cpu_temperature, theApp.m_taskbar_data));
        temp += t;
    }
#endif
    tip_info += temp;

    // GPU: usage + temperature
    if (theApp.m_gpu_usage >= 0)
    {
        temp.Format(_T("\r\n\u2022 %s: %d %%"), CCommon::LoadText(IDS_GPU_USAGE), theApp.m_gpu_usage);
#ifndef WITHOUT_TEMPERATURE
        if (theApp.m_gpu_temperature > 0)
        {
            CString t;
            t.Format(_T("  |  %s"), CCommon::TemperatureToString(theApp.m_gpu_temperature, theApp.m_taskbar_data));
            temp += t;
        }
#endif
        tip_info += temp;
    }
#ifndef WITHOUT_TEMPERATURE
    else if (theApp.m_gpu_temperature > 0)
    {
        temp.Format(_T("\r\n\u2022 %s: %s"), CCommon::LoadText(IDS_GPU_TEMPERATURE), CCommon::TemperatureToString(theApp.m_gpu_temperature, theApp.m_taskbar_data));
        tip_info += temp;
    }
#endif

    // Memory: percentage + used / total
    temp.Format(_T("\r\n\u2022 %s: %d %%  (%s / %s)"), CCommon::LoadText(IDS_MEMORY_USAGE),
        theApp.m_memory_usage,
        CCommon::KBytesToString(theApp.m_used_memory),
        CCommon::KBytesToString(theApp.m_total_memory));
    tip_info += temp;

    // Disk: usage + temperature
    if (theApp.m_hdd_usage >= 0)
    {
        temp.Format(_T("\r\n\u2022 %s: %d %%"), CCommon::LoadText(IDS_HDD_USAGE), theApp.m_hdd_usage);
#ifndef WITHOUT_TEMPERATURE
        if (theApp.m_hdd_temperature > 0)
        {
            CString t;
            t.Format(_T("  |  %s"), CCommon::TemperatureToString(theApp.m_hdd_temperature, theApp.m_taskbar_data));
            temp += t;
        }
#endif
        tip_info += temp;
    }
#ifndef WITHOUT_TEMPERATURE
    else if (theApp.m_hdd_temperature > 0)
    {
        temp.Format(_T("\r\n\u2022 %s: %s"), CCommon::LoadText(IDS_HDD_TEMPERATURE), CCommon::TemperatureToString(theApp.m_hdd_temperature, theApp.m_taskbar_data));
        tip_info += temp;
    }
    if (theApp.m_main_board_temperature > 0)
    {
        temp.Format(_T("\r\n\u2022 %s: %s"), CCommon::LoadText(IDS_MAINBOARD_TEMPERATURE), CCommon::TemperatureToString(theApp.m_main_board_temperature, theApp.m_taskbar_data));
        tip_info += temp;
    }
#endif

    //Add tooltip for plugin item
    tip_info += theApp.GetPlauginTooltipInfo().c_str();

    return tip_info;
}

void CTaskBarDlg::SetTextFont()
{
    //If m_font is already attached to a font resource object, release it
    if (m_font.m_hObject)
    {
        m_font.DeleteObject();
    }
    //Create new font (clamped to taskbar limits: 5..15)
    theApp.m_taskbar_data.font.size = (std::max)(MIN_FONT_SIZE, (std::min)(MAX_TASKBAR_FONT_SIZE, theApp.m_taskbar_data.font.size));
    theApp.m_taskbar_data.font.Create(m_font, GetDPI());
}

void CTaskBarDlg::ApplySettings()
{
    SetTextFont();
    ApplyWindowTransparentColor();
    if (::IsWindow(m_tool_tips.GetSafeHwnd()))
        DarkMode::SetTooltipOpacity(m_tool_tips.GetSafeHwnd(), theApp.m_taskbar_data.tooltip_opacity);
    CalculateWindowSize();
    Invalidate(FALSE);
}

void CTaskBarDlg::CalculateWindowSize()
{
    bool horizontal_arrange = theApp.m_taskbar_data.horizontal_arrange && m_taskbar_on_top_or_bottom;
    if (theApp.m_taskbar_data.display_item.IsEmpty() && theApp.m_taskbar_data.plugin_display_item.data().empty())
        theApp.m_taskbar_data.display_item.Add(TDI_UP);        //Display at least one item

    m_item_widths.clear();
    //Width of displayed item
    std::map<CommonDisplayItem, ItemWidth> item_widths;

    m_pDC->SelectObject(&m_font);
    //Calculate label and value widths
    //const auto& item_map = theApp.m_taskbar_data.disp_str.GetAllItems();
    for (auto iter = theApp.m_plugins.AllDisplayItemsWithPlugins().begin(); iter != theApp.m_plugins.AllDisplayItemsWithPlugins().end(); ++iter)
    {
        if (iter->IsPlugin())
        {
            auto plugin = iter->PluginItem();
            if (plugin != nullptr && theApp.m_taskbar_data.plugin_display_item.Contains(plugin->GetItemId()))
            {
                //Label width
                int& label_width{ item_widths[*iter].label_width };
                //Value width
                int& value_width{ item_widths[plugin].value_width };
                if (plugin->IsCustomDraw())
                {
                    label_width = 0;
                    value_width = theApp.m_plugins.GetItemWidth(plugin, m_pDC);
                }
                else
                {
                    CString lable_text = TrimRightSpaces(theApp.m_taskbar_data.disp_str.GetConst(plugin).c_str());
                    label_width = m_pDC->GetTextExtent(lable_text).cx;
                    value_width = MeasureValueWidthPx(m_pDC, &m_font, plugin->GetItemValueSampleText(), GetDPI());
                }
            }
        }
        else
        {
            //Label width (trimmed so trailing spaces never double-up with label_value_gap)
            item_widths[*iter].label_width = m_pDC->GetTextExtent(TrimRightSpaces(theApp.m_taskbar_data.disp_str.GetConst(*iter).c_str())).cx;
            //Value width (exact tight unit spacing)
            CString sample_str = iter->GetItemValueSampleText(false);
            item_widths[*iter].value_width = MeasureValueWidthPx(m_pDC, &m_font, sample_str, GetDPI());
        }
    }

    auto item_order{ theApp.m_taskbar_data.item_order.GetAllDisplayItemsWithOrder() };
    for (const auto& item : item_order)
    {
        if (theApp.IsTaksbarItemDisplayed(item))
        {
            ItemWidthInfo width_info = item;
            width_info.item_width = item_widths[item];
            m_item_widths.push_back(width_info);
        }
    }

    int item_count = static_cast<int>(m_item_widths.size());

    auto last_window_width{ m_window_width };
    auto last_window_height{ m_window_height };

    //Calculate total window width/height and rectangle area with uniform mathematical column alignment
    const int label_value_gap = DPI(3);
    if (IsTasksbarOnTopOrBottom())  //When the taskbar is at the top or bottom of the desktop
    {
        if (!horizontal_arrange)
            m_window_height = TASKBAR_WND_HEIGHT;
        else
            m_window_height = TASKBAR_WND_HEIGHT * 2 / 3;

        m_window_width = 0;
        if (theApp.m_taskbar_data.horizontal_arrange)   //When arranged horizontally
        {
            int item_space = DPI(theApp.m_taskbar_data.item_space);
            int current_x = item_space;
            for (auto iter = m_item_widths.begin(); iter != m_item_widths.end(); ++iter)
            {
                iter->is_double_line = false;
                iter->col_label_width = iter->item_width.label_width;
                int w = iter->item_width.TotalWidth(label_value_gap);
                m_item_rects[*iter].SetRect(current_x, 0, current_x + w, m_window_height);
                current_x += w + item_space;
            }
            m_window_width = current_x;   // Symmetric left/right outer margins and inter-item gaps
        }
        else        //When not arranged horizontally, arrange in pairs of two
        {
            int item_space = DPI(theApp.m_taskbar_data.item_space);
            int current_x = item_space; // Left outer margin matches inter-column gap

            //Calculate vertical positions of top and bottom areas when grouped in pairs
            int item_height = m_window_height / 2;
            int y_pos_up = -DPI(theApp.m_taskbar_data.vertical_margin) / 2;
            int y_pos_down = y_pos_up + item_height + DPI(theApp.m_taskbar_data.vertical_margin);

            bool has_first_item = false;
            auto first_iter = m_item_widths.end();

            for (auto iter = m_item_widths.begin(); iter != m_item_widths.end(); ++iter)
            {
                if (iter->IsDoubleLineExclusive())
                {
                    if (has_first_item)
                    {
                        // Solo unpaired item: stack value centered directly beneath label
                        int col_width = first_iter->item_width.MaxWidth() + DPI(2);
                        m_item_rects[*first_iter].SetRect(current_x, 0, current_x + col_width, m_window_height);
                        first_iter->is_double_line = true;
                        first_iter->col_label_width = first_iter->item_width.label_width;

                        current_x += col_width + item_space;
                        has_first_item = false;
                    }

                    int col_width = iter->item_width.MaxWidth() + DPI(2);
                    m_item_rects[*iter].SetRect(current_x, 0, current_x + col_width, m_window_height);
                    iter->is_double_line = true;
                    iter->col_label_width = iter->item_width.label_width;

                    current_x += col_width + item_space;
                }
                else
                {
                    iter->is_double_line = false;
                    if (!has_first_item)
                    {
                        first_iter = iter;
                        has_first_item = true;
                    }
                    else
                    {
                        // Paired 2-row column: share max label width and max value width with uniform gap
                        int col_lbl_w = max(first_iter->item_width.label_width, iter->item_width.label_width);
                        int col_val_w = max(first_iter->item_width.value_width, iter->item_width.value_width);
                        int col_gap = (col_lbl_w > 0 && col_val_w > 0) ? label_value_gap : 0;
                        int col_width = col_lbl_w + col_gap + col_val_w;

                        first_iter->col_label_width = col_lbl_w;
                        iter->col_label_width = col_lbl_w;

                        m_item_rects[*first_iter].SetRect(current_x, y_pos_up, current_x + col_width, y_pos_up + item_height);
                        m_item_rects[*iter].SetRect(current_x, y_pos_down, current_x + col_width, y_pos_down + item_height);

                        current_x += col_width + item_space;
                        has_first_item = false;
                    }
                }
            }

            // Unpaired trailing single item (e.g. MEM: alone): stack value centered beneath label
            if (has_first_item)
            {
                int col_width = first_iter->item_width.MaxWidth() + DPI(2);
                m_item_rects[*first_iter].SetRect(current_x, 0, current_x + col_width, m_window_height);
                first_iter->is_double_line = true;
                first_iter->col_label_width = first_iter->item_width.label_width;

                current_x += col_width + item_space;
            }

            m_window_width = current_x;
        }
    }
    else        //When the taskbar is on the left or right edge of the desktop
    {
        int max_lbl_w = 0;
        int max_val_w = 0;
        for (const auto& it : m_item_widths)
        {
            if (!it.IsDoubleLineExclusive())
            {
                max_lbl_w = max(max_lbl_w, it.item_width.label_width);
                max_val_w = max(max_val_w, it.item_width.value_width);
            }
        }
        int shared_w = max_lbl_w + ((max_lbl_w > 0 && max_val_w > 0) ? label_value_gap : 0) + max_val_w;
        m_window_width = shared_w;
        m_window_height = 0;
        CRect item_rect;
        for (auto iter = m_item_widths.begin(); iter != m_item_widths.end(); ++iter)
        {
            iter->col_label_width = iter->IsDoubleLineExclusive() ? iter->item_width.label_width : max_lbl_w;
            if (iter->IsDoubleLineExclusive())
                m_window_width = max(m_window_width, iter->item_width.MaxWidth() + DPI(2));

            int item_height = iter->IsDoubleLineExclusive() ? TASKBAR_WND_HEIGHT : (TASKBAR_WND_HEIGHT / 2);
            item_rect.top = m_window_height;
            item_rect.bottom = item_rect.top + item_height;
            int item_width = min(m_window_width, m_rcTaskbar.Width() - DPI(2));
            item_rect.left = 0;
            item_rect.right = item_rect.left + item_width;
            m_item_rects[*iter] = item_rect;

            m_window_height += item_height;
            m_window_height += DPI(theApp.m_taskbar_data.item_space);
        }
    }

    // If the window size changed, reposition the taskbar window
    if (last_window_width != m_window_width || last_window_height != m_window_height) {
        WidthChanged();
    }

    m_rect.right = m_rect.left + m_window_width;
    m_rect.bottom = m_rect.top + m_window_height;

}

void CTaskBarDlg::SetToolTipsTopMost()
{
    m_tool_tips.SetWindowPos(&wndTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE);
}

void CTaskBarDlg::SetTooltipOpacityLive(int opacityPct, bool save_config)
{
    int clamped = (std::max)(10, (std::min)(100, opacityPct));
    theApp.m_taskbar_data.tooltip_opacity = clamped;
    if (::IsWindow(m_tool_tips.GetSafeHwnd()))
        DarkMode::SetTooltipOpacity(m_tool_tips.GetSafeHwnd(), clamped);
    if (!save_config)
        return;
    HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
    if (hOpt != NULL && ::IsWindow(hOpt))
    {
        if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
            pOpt->m_tab2_dlg.SyncTooltipOpacityLive();
    }
    theApp.SaveConfig();
}

void CTaskBarDlg::SetBackOpacityLive(int opacityPct, bool save_config)
{
    int clamped = (std::max)(0, (std::min)(100, opacityPct));
    // Single source of truth: 0% = Transparent background enabled, >0% = disabled
    theApp.m_taskbar_data.SetTaskabrTransparent(clamped == 0);
    // Automatically enable Direct2D alpha rendering when opacity < 100 so translucency works cleanly for any color
    if (clamped < 100 && theApp.m_taskbar_data.disable_d2d && CTaskBarDlgDrawCommonSupport::CheckSupport())
        theApp.m_taskbar_data.disable_d2d = false;
    theApp.m_taskbar_data.back_opacity = clamped;

    bool needsReopen = (!theApp.m_taskbar_data.auto_set_background_color && !theApp.m_taskbar_data.disable_d2d && clamped < 100 && !IsUsingAlphaRenderer());
    if (needsReopen && save_config && theApp.m_pMainWnd != nullptr && ::IsWindow(theApp.m_pMainWnd->GetSafeHwnd()))
    {
        HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
        if (hOpt != NULL && ::IsWindow(hOpt))
        {
            if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
                pOpt->m_tab2_dlg.SyncTooltipOpacityLive();
        }
        theApp.SaveConfig();
        ::PostMessage(theApp.m_pMainWnd->GetSafeHwnd(), WM_REOPEN_TASKBAR_WND, 0, 0);
        return;
    }
    if (::IsWindow(m_hWnd))
    {
        Invalidate(FALSE);
        UpdateWindow();
    }
    if (!save_config)
        return;
    HWND hOpt = CBaseDialog::GetUniqueHandel(_T("OptionsDlg"));
    if (hOpt != NULL && ::IsWindow(hOpt))
    {
        if (COptionsDlg* pOpt = dynamic_cast<COptionsDlg*>(CWnd::FromHandlePermanent(hOpt)))
            pOpt->m_tab2_dlg.SyncTooltipOpacityLive();
    }
    theApp.SaveConfig();
}

void CTaskBarDlg::UpdateToolTips()
{
    if (theApp.m_taskbar_data.show_tool_tip && IsWindow(m_tool_tips.GetSafeHwnd()))
    {
        CString tip_info = GetMouseTipsInfo();
        static HWND s_last_tb_hwnd = nullptr;
        static CString s_last_tb_tip;
        if (m_tool_tips.GetSafeHwnd() != s_last_tb_hwnd || tip_info != s_last_tb_tip)
        {
            s_last_tb_hwnd = m_tool_tips.GetSafeHwnd();
            s_last_tb_tip = tip_info;
            m_tool_tips.UpdateTipText(tip_info, this);
        }
    }
}

bool CTaskBarDlg::IsItemShow(DisplayItem item)
{
    return (theApp.m_taskbar_data.display_item.Contains(item));
}

bool CTaskBarDlg::IsShowCpuMemory()
{
    return (theApp.m_taskbar_data.display_item.Contains(TDI_CPU) || theApp.m_taskbar_data.display_item.Contains(TDI_MEMORY));
}

bool CTaskBarDlg::IsShowNetSpeed()
{
    return (theApp.m_taskbar_data.display_item.Contains(TDI_UP) || theApp.m_taskbar_data.display_item.Contains(TDI_DOWN));
}

bool CTaskBarDlg::IsTaskbarCloseToIconEnable(bool taskbar_wnd_on_left)
{
    //On Windows 11, when the taskbar window is on the right, checking "position taskbar window near icons instead of taskbar edge" causes overlap with icons
    //Because the "MSTaskSwWClass" window rect is no longer the area of the taskbar icon/minimize buttons
    return theApp.m_win_version.IsWindows11OrLater() &&
        CWindowsSettingHelper::IsTaskbarCenterAlign() && taskbar_wnd_on_left;
}

BOOL CTaskBarDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // TODO:  Add extra initialization here
    SetWindowText(TASKBAR_WINDOW_NAME);
    // Check whether MicrosoftWindows.Client.WebExperience (aka Windows Web Experience Pack) is installed
    theApp.m_taskbar_data.is_windows_web_experience_detected =
        WindowsWebExperienceDetector::IsDetected();
    // Disable necessary rendering options based on taskbar window settings; D2D rendering is used only when transparent and D2D is supported
    DisableRenderFeatureIfNecessary(m_supported_render_enums);
    //Set whether to hide taskbar icon
    ModifyStyleEx(0, WS_EX_TOOLWINDOW);

    m_pDC = GetDC();

    m_hTaskbar = FindTaskbarHandle(m_is_secondary_display); //Find taskbar window handle
    ::GetWindowRect(m_hTaskbar, m_rcTaskbar);   //Get taskbar rectangle

    //Set window transparent color
    ApplyWindowTransparentColor();

    InitTaskbarWnd();
    m_connot_insert_to_task_bar = !(::SetParent(this->m_hWnd, GetParentHwnd())); //Set the application window as a child window of the taskbar

    //Get the monitor from the determined minimized taskbar window rect and retrieve its DPI (Windows 8.1 and later)
    if (theApp.m_win_version.IsWindows8Point1OrLater())
    {
        UINT dpi_x, dpi_y;
        if (theApp.DPIFromRect(GetRectForDpiCheck(), &dpi_x, &dpi_y))
            SetDPI(dpi_x);
        else
            SetDPI(theApp.GetDpi());
    }
    else
    {
        SetDPI(theApp.GetDpi());
    }

    //Set font
    SetTextFont();
    m_pDC->SelectObject(&m_font);

    CheckTaskbarOnTopOrBottom();
    CalculateWindowSize();
    m_rect.SetRectEmpty();
    m_rect.bottom = m_window_height;
    m_rect.right = m_rect.left + m_window_width;
    m_error_code = GetLastError();
    AdjustWindowPos(true);

    SetBackgroundColor(theApp.m_taskbar_data.back_color);

    //Initialize tooltip (disable fade/animate for custom opacity; 1s initial/reshow delay so fast right-clicks never overlap)
    if (IsWindow(GetSafeHwnd()) && m_tool_tips.Create(this, TTS_ALWAYSTIP | TTS_NOFADE | TTS_NOANIMATE) && IsWindow(m_tool_tips.GetSafeHwnd()))
    {
        DarkMode::ApplyToTooltip(m_tool_tips.GetSafeHwnd(), 3500, m_hWnd);
        DarkMode::SetTooltipOpacity(m_tool_tips.GetSafeHwnd(), theApp.m_taskbar_data.tooltip_opacity);
        m_tool_tips.SetDelayTime(TTDT_INITIAL, 1000);
        m_tool_tips.SetDelayTime(TTDT_RESHOW, 1000);
        m_tool_tips.SetMaxTipWidth(600);
        m_tool_tips.AddTool(this, _T(""));
        SetToolTipsTopMost();       //Set tooltip to always stay on top
    }

    SetTimer(TASKBAR_TIMER, 1000, NULL);

    return TRUE;  // return TRUE unless you set the focus to a control
                  // Exception: OCX property pages should return FALSE
}

void CTaskBarDlg::OnCancel()
{
    // TODO: Add specialized code here and/or call the base class
    //SaveConfig();

    //Close all windows whose parent is the taskbar window
    for (const auto& item : CBaseDialog::AllUniqueHandels())
    {
        HWND parent = ::GetParent(item.second);
        if (parent == GetSafeHwnd())
        {
            ::SendMessage(item.second, WM_COMMAND, IDCANCEL, 0);
        }
    }

    DestroyWindow();
    ResetTaskbarPos();

    //CDialogEx::OnCancel();
}

void CTaskBarDlg::OnRButtonDown(UINT nFlags, CPoint point)
{
    if (::IsWindow(m_tool_tips.GetSafeHwnd()))
    {
        m_tool_tips.Pop();
        ::ShowWindow(m_tool_tips.GetSafeHwnd(), SW_HIDE);
        m_tool_tips.Activate(FALSE);
    }
    // Consume cleanly so WM_RBUTTONDOWN / WM_CONTEXTMENU never leak to Shell_TrayWnd (Windows taskbar)
}

void CTaskBarDlg::OnContextMenu(CWnd* /*pWnd*/, CPoint point)
{
    // Keyboard context menu (Shift+F10 / Menu key) opens our menu; mouse right-clicks are handled in OnRButtonUp
    if (point.x == -1 && point.y == -1)
        OnRButtonUp(0, CPoint(0, 0));
    // Never forward to base/DefWindowProc, otherwise Shell_TrayWnd opens the Windows taskbar menu
}

LRESULT CTaskBarDlg::OnNcHitTest(CPoint /*point*/)
{
    return HTCLIENT;
}

void CTaskBarDlg::OnRButtonUp(UINT nFlags, CPoint point)
{
    // TODO: Add message handler code here and/or call default
    m_menu_popuped = true;
    if (::IsWindow(m_tool_tips.GetSafeHwnd()))
    {
        m_tool_tips.Pop();
        ::ShowWindow(m_tool_tips.GetSafeHwnd(), SW_HIDE);
        m_tool_tips.Activate(FALSE);
    }
    ITMPlugin* plugin{};
    bool is_plugin_item_clicked = (CheckClickedItem(point) && m_clicked_item.IsPlugin() && m_clicked_item.PluginItem() != nullptr);
    if (is_plugin_item_clicked)
    {
        plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
        if (plugin != nullptr && plugin->GetAPIVersion() >= 3)
        {
            if (m_clicked_item.PluginItem()->OnMouseEvent(IPluginItem::MT_RCLICKED, point.x, point.y, (void*)GetSafeHwnd(), IPluginItem::MF_TASKBAR_WND) != 0)
                return;
        }
    }

    CPoint point1;  //Define a position used to determine cursor location
    GetCursorPos(&point1);  //Get current cursor position so the menu can follow the cursor
    CMenu* pMenu = (is_plugin_item_clicked ? theApp.m_taskbar_menu_plugin.GetSubMenu(0) : theApp.m_taskbar_menu.GetSubMenu(0));
    if (pMenu != nullptr)
    {
        if (plugin != nullptr)
        {
            //Change the plugin menu display text in the context menu to the plugin name
            const int PLUGIN_ITEM_INDEX = pMenu->GetMenuItemCount() - 1;    //Plugin item is the last item in the menu
            pMenu->ModifyMenu(PLUGIN_ITEM_INDEX, MF_BYPOSITION, PLUGIN_ITEM_INDEX, plugin->GetInfo(ITMPlugin::TMI_NAME));
            //Get plugin icon
            HICON plugin_icon{};
            if (plugin->GetAPIVersion() >= 5)
                plugin_icon = (HICON)plugin->GetPluginIcon();
            //Set plugin icon
            if (plugin_icon != nullptr)
                CMenuIcon::AddIconToMenuItem(pMenu->GetSafeHmenu(), PLUGIN_ITEM_INDEX, TRUE, plugin_icon);
        }
        //Update plugin submenu
        theApp.UpdatePluginMenu(&theApp.m_taskbar_menu_plugin_sub_menu, plugin, 2);
        // Align context menu flush above/beside the taskbar and lined up with the metrics window
        OnInitMenu(pMenu);
        CRect rcTbWnd{}, rcTaskbar{};
        GetWindowRect(&rcTbWnd);
        if (m_hTaskbar != nullptr && ::IsWindow(m_hTaskbar))
            ::GetWindowRect(m_hTaskbar, &rcTaskbar);
        else
            rcTaskbar = rcTbWnd;
        HMONITOR hMon = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{ sizeof(mi) };
        if (hMon && ::GetMonitorInfoW(hMon, &mi))
        {
            SIZE menuSz = DarkMode::MeasurePopupMenuSize(pMenu->GetSafeHmenu(), m_hWnd);
            int gap = theApp.DPI(2);
            int x = rcTbWnd.left;
            int y = rcTaskbar.top - gap;
            UINT flags = TPM_RIGHTBUTTON;

            bool isHorizontal = (rcTaskbar.Width() >= rcTaskbar.Height());
            if (isHorizontal)
            {
                bool isTop = (rcTaskbar.top - mi.rcMonitor.top) < (mi.rcMonitor.bottom - rcTaskbar.bottom);
                if (rcTbWnd.left + menuSz.cx <= mi.rcMonitor.right)
                {
                    x = (std::max)(static_cast<int>(mi.rcMonitor.left), static_cast<int>(rcTbWnd.left));
                    flags |= TPM_LEFTALIGN;
                }
                else
                {
                    x = (std::min)(static_cast<int>(mi.rcMonitor.right), static_cast<int>(rcTbWnd.right));
                    flags |= TPM_RIGHTALIGN;
                }
                if (isTop)
                {
                    y = (std::max)(static_cast<int>(rcTaskbar.bottom), static_cast<int>(rcTbWnd.bottom)) + gap;
                    flags |= TPM_TOPALIGN;
                }
                else
                {
                    y = (std::min)(static_cast<int>(rcTaskbar.top), static_cast<int>(rcTbWnd.top)) - gap;
                    flags |= TPM_BOTTOMALIGN;
                }
            }
            else
            {
                bool isLeft = (rcTaskbar.left - mi.rcMonitor.left) < (mi.rcMonitor.right - rcTaskbar.right);
                x = isLeft
                    ? (std::max)(static_cast<int>(rcTaskbar.right), static_cast<int>(rcTbWnd.right)) + gap
                    : (std::min)(static_cast<int>(rcTaskbar.left), static_cast<int>(rcTbWnd.left)) - gap;
                flags |= isLeft ? TPM_LEFTALIGN : TPM_RIGHTALIGN;
                if (rcTbWnd.top + menuSz.cy <= mi.rcMonitor.bottom)
                {
                    y = (std::max)(static_cast<int>(mi.rcMonitor.top), static_cast<int>(rcTbWnd.top));
                    flags |= TPM_TOPALIGN;
                }
                else
                {
                    y = (std::min)(static_cast<int>(mi.rcMonitor.bottom), static_cast<int>(rcTbWnd.bottom));
                    flags |= TPM_BOTTOMALIGN;
                }
            }
            ::SetForegroundWindow(m_hWnd);
            pMenu->TrackPopupMenu(flags, x, y, this);
            ::PostMessage(m_hWnd, WM_NULL, 0, 0);
        }
        else
        {
            ::SetForegroundWindow(m_hWnd);
            pMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_BOTTOMALIGN | TPM_RIGHTBUTTON, rcTbWnd.left, rcTbWnd.top, this);
            ::PostMessage(m_hWnd, WM_NULL, 0, 0);
        }
    }
    m_menu_popuped = false;
    if (::IsWindow(m_tool_tips.GetSafeHwnd()))
        m_tool_tips.Activate(TRUE);
    // Do NOT call CDialogEx::OnRButtonUp (point1 is screen coords and DefWindowProc can emit WM_CONTEXTMENU to Shell_TrayWnd)
}

void CTaskBarDlg::OnInitMenu(CMenu* pMenu)
{
    CDialogEx::OnInitMenu(pMenu);

    // TODO: Add message handler code here
    // Dynamically match Show (na/no) vs Hide (da/do) labels across all 21 languages
    {
        const wchar_t* mainLabel = LocalizedExtras::GetDesktopWidgetsToggleText(!theApp.m_cfg_data.m_hide_main_window);
        MENUITEMINFOW miiMain{};
        miiMain.cbSize = sizeof(miiMain);
        miiMain.fMask = MIIM_STRING;
        miiMain.dwTypeData = const_cast<LPWSTR>(mainLabel);
        ::SetMenuItemInfoW(pMenu->GetSafeHmenu(), ID_SHOW_MAIN_WND, FALSE, &miiMain);

        const wchar_t* tbLabel = LocalizedExtras::GetTaskbarMetricsToggleText(theApp.m_cfg_data.m_show_task_bar_wnd);
        MENUITEMINFOW miiTb{};
        miiTb.cbSize = sizeof(miiTb);
        miiTb.fMask = MIIM_STRING;
        miiTb.dwTypeData = const_cast<LPWSTR>(tbLabel);
        ::SetMenuItemInfoW(pMenu->GetSafeHmenu(), ID_SHOW_TASK_BAR_WND, FALSE, &miiTb);
    }
    pMenu->CheckMenuItem(ID_SHOW_MAIN_WND, MF_BYCOMMAND | (!theApp.m_cfg_data.m_hide_main_window ? MF_CHECKED : MF_UNCHECKED));

    pMenu->EnableMenuItem(ID_SELECT_ALL_CONNECTION, MF_BYCOMMAND | (theApp.m_general_data.show_all_interface ? MF_GRAYED : MF_ENABLED));
    pMenu->EnableMenuItem(ID_CHECK_UPDATE, MF_BYCOMMAND | (theApp.IsCheckingForUpdate() ? MF_GRAYED : MF_ENABLED));

    // Idempotently group the 3 Taskbar metric dialogs under one submenu "Metric Options \"Taskbar\""
    {
        constexpr UINT ID_OPEN_TASKBAR_TEXT_SETTINGS = 0x7712;
        constexpr UINT ID_OPEN_TASKBAR_COLOR_SETTINGS = 0x7714;
        HMENU hMenu = pMenu->GetSafeHmenu();
        int cnt = ::GetMenuItemCount(hMenu);
        int dispPos = -1, metricSubPos = -1;
        HMENU hMetricSub = nullptr;
        for (int idx = 0; idx < cnt; ++idx)
        {
            UINT cid = ::GetMenuItemID(hMenu, idx);
            if (cid == ID_DISPLAY_SETTINGS) dispPos = idx;
            else if (HMENU hSub = ::GetSubMenu(hMenu, idx))
            {
                int subCnt = ::GetMenuItemCount(hSub);
                for (int j = 0; j < subCnt; ++j)
                {
                    if (::GetMenuItemID(hSub, j) == ID_DISPLAY_SETTINGS)
                    {
                        metricSubPos = idx;
                        hMetricSub = hSub;
                        break;
                    }
                }
            }
        }
        // Remove any legacy flat entries if present
        for (int idx = ::GetMenuItemCount(hMenu) - 1; idx >= 0; --idx)
        {
            UINT cid = ::GetMenuItemID(hMenu, idx);
            if (cid == ID_OPEN_TASKBAR_TEXT_SETTINGS || cid == ID_OPEN_TASKBAR_COLOR_SETTINGS)
                ::DeleteMenu(hMenu, static_cast<UINT>(idx), MF_BYPOSITION);
        }
        CString subLbl = LocalizedExtras::GetMetricOptionsMenuLabel(false) + L"...";
        // Replace legacy 3-item submenu with a single direct clickable menu item opening the unified window
        if (hMetricSub != nullptr && metricSubPos >= 0)
        {
            ::DeleteMenu(hMenu, static_cast<UINT>(metricSubPos), MF_BYPOSITION);
            hMetricSub = nullptr;
        }
        bool hasDirect = false;
        for (int idx = 0; idx < ::GetMenuItemCount(hMenu); ++idx)
        {
            if (::GetMenuItemID(hMenu, idx) == ID_DISPLAY_SETTINGS)
            {
                MENUITEMINFOW miiDisp{};
                miiDisp.cbSize = sizeof(miiDisp);
                miiDisp.fMask = MIIM_STRING;
                miiDisp.dwTypeData = const_cast<LPWSTR>(subLbl.GetString());
                ::SetMenuItemInfoW(hMenu, ID_DISPLAY_SETTINGS, FALSE, &miiDisp);
                hasDirect = true;
                break;
            }
        }
        if (!hasDirect)
        {
            // Collapse orphaned separator if present
            int insertPos = -1, optPos = -1;
            for (int idx = 0; idx < ::GetMenuItemCount(hMenu); ++idx)
            {
                UINT cid = ::GetMenuItemID(hMenu, idx);
                if (cid == ID_OPTIONS2)
                    optPos = idx;
                else if (HMENU hSub = ::GetSubMenu(hMenu, idx))
                {
                    for (int j = 0; j < ::GetMenuItemCount(hSub); ++j)
                    {
                        if (::GetMenuItemID(hSub, j) == ID_CHANGE_NOTIFY_ICON)
                        {
                            insertPos = idx;
                            break;
                        }
                    }
                }
            }
            if (insertPos < 0)
                insertPos = optPos;
            if (insertPos >= 0)
            {
                ::InsertMenuW(hMenu, static_cast<UINT>(insertPos), MF_BYPOSITION | MF_STRING, ID_DISPLAY_SETTINGS, subLbl.GetString());
                CMenuIcon::AddIconToMenuItem(hMenu, ID_DISPLAY_SETTINGS, FALSE, theApp.GetMenuIcon(IDI_ITEM));
            }
        }
        // Idempotently insert/update both opacity submenus directly below Metric Options "Taskbar":
        // 1) Background color opacity (0%..100%), 2) Hover-tooltip opacity (10%..100%).
        {
            int dispItemPos = -1, bgOpPos = -1, tipOpPos = -1;
            HMENU hBgOpSub = nullptr;
            HMENU hTipOpSub = nullptr;
            for (int idx = 0; idx < ::GetMenuItemCount(hMenu); ++idx)
            {
                UINT cid = ::GetMenuItemID(hMenu, idx);
                if (cid == ID_DISPLAY_SETTINGS)
                    dispItemPos = idx;
                else if (HMENU hSub = ::GetSubMenu(hMenu, idx))
                {
                    for (int j = 0; j < ::GetMenuItemCount(hSub); ++j)
                    {
                        UINT scid = ::GetMenuItemID(hSub, j);
                        if (scid == (ID_TB_BACK_OPACITY_BASE + 10))
                        {
                            bgOpPos = idx;
                            hBgOpSub = hSub;
                            break;
                        }
                        if (scid == (ID_TB_TIP_OPACITY_BASE + 9))
                        {
                            tipOpPos = idx;
                            hTipOpSub = hSub;
                            break;
                        }
                    }
                }
            }
            auto bgTx = LocalizedExtras::GetTaskbarBackOpacityTexts();
            if (!hBgOpSub && dispItemPos >= 0)
            {
                hBgOpSub = ::CreatePopupMenu();
                if (hBgOpSub)
                {
                    ::InsertMenuW(hMenu, static_cast<UINT>(dispItemPos + 1), MF_BYPOSITION | MF_POPUP | MF_STRING,
                        reinterpret_cast<UINT_PTR>(hBgOpSub), bgTx.lbl_menu);
                    CMenuIcon::AddIconToMenuItem(hMenu, static_cast<UINT>(dispItemPos + 1), TRUE,
                        DarkMode::CreateMonochromeMenuIcon(4, theApp.DPI(16)));
                    bgOpPos = dispItemPos + 1;
                    if (tipOpPos >= bgOpPos) ++tipOpPos;
                }
            }
            else if (hBgOpSub && bgOpPos >= 0)
            {
                MENUITEMINFOW miiB{};
                miiB.cbSize = sizeof(miiB);
                miiB.fMask = MIIM_STRING;
                miiB.dwTypeData = const_cast<LPWSTR>(bgTx.lbl_menu);
                ::SetMenuItemInfoW(hMenu, static_cast<UINT>(bgOpPos), TRUE, &miiB);
            }
            if (hBgOpSub)
            {
                while (::GetMenuItemCount(hBgOpSub) > 0)
                    ::DeleteMenu(hBgOpSub, 0, MF_BYPOSITION);
                UINT checkedId = 0;
                for (int i = 10; i >= 0; --i)
                {
                    UINT stepId = ID_TB_BACK_OPACITY_BASE + static_cast<UINT>(i);
                    wchar_t label[16]{};
                    swprintf_s(label, L"%d%%", kTbBackOpacitySteps[i]);
                    ::AppendMenuW(hBgOpSub, MF_STRING, stepId, label);
                    if (!theApp.m_taskbar_data.IsTaskbarTransparent() && theApp.m_taskbar_data.back_opacity == kTbBackOpacitySteps[i])
                        checkedId = stepId;
                    else if (theApp.m_taskbar_data.IsTaskbarTransparent() && kTbBackOpacitySteps[i] == 0)
                        checkedId = stepId;
                }
                if (checkedId != 0)
                    ::CheckMenuRadioItem(hBgOpSub, ID_TB_BACK_OPACITY_BASE, ID_TB_BACK_OPACITY_BASE + 10, checkedId, MF_BYCOMMAND);
                CMenuIcon::ApplyBlueRadioMarks(hBgOpSub, ID_TB_BACK_OPACITY_BASE, ID_TB_BACK_OPACITY_BASE + 10, false);
            }

            std::wstring tipOpLbl = LocalizedExtras::GetTooltipOpacityMenuLabel(false);
            int tipInsertAfter = (bgOpPos >= 0) ? bgOpPos : dispItemPos;
            if (!hTipOpSub && tipInsertAfter >= 0)
            {
                hTipOpSub = ::CreatePopupMenu();
                if (hTipOpSub)
                {
                    ::InsertMenuW(hMenu, static_cast<UINT>(tipInsertAfter + 1), MF_BYPOSITION | MF_POPUP | MF_STRING,
                        reinterpret_cast<UINT_PTR>(hTipOpSub), tipOpLbl.c_str());
                    CMenuIcon::AddIconToMenuItem(hMenu, static_cast<UINT>(tipInsertAfter + 1), TRUE,
                        DarkMode::CreateMonochromeMenuIcon(4, theApp.DPI(16)));
                }
            }
            else if (hTipOpSub && tipOpPos >= 0)
            {
                MENUITEMINFOW miiT{};
                miiT.cbSize = sizeof(miiT);
                miiT.fMask = MIIM_STRING;
                miiT.dwTypeData = const_cast<LPWSTR>(tipOpLbl.c_str());
                ::SetMenuItemInfoW(hMenu, static_cast<UINT>(tipOpPos), TRUE, &miiT);
            }
            if (hTipOpSub)
            {
                while (::GetMenuItemCount(hTipOpSub) > 0)
                    ::DeleteMenu(hTipOpSub, 0, MF_BYPOSITION);
                UINT checkedId = 0;
                for (int i = 9; i >= 0; --i)
                {
                    UINT stepId = ID_TB_TIP_OPACITY_BASE + static_cast<UINT>(i);
                    wchar_t label[16]{};
                    swprintf_s(label, L"%d%%", kTbTipOpacitySteps[i]);
                    ::AppendMenuW(hTipOpSub, MF_STRING, stepId, label);
                    if (theApp.m_taskbar_data.tooltip_opacity == kTbTipOpacitySteps[i])
                        checkedId = stepId;
                }
                if (checkedId != 0)
                    ::CheckMenuRadioItem(hTipOpSub, ID_TB_TIP_OPACITY_BASE, ID_TB_TIP_OPACITY_BASE + 9, checkedId, MF_BYCOMMAND);
                CMenuIcon::ApplyBlueRadioMarks(hTipOpSub, ID_TB_TIP_OPACITY_BASE, ID_TB_TIP_OPACITY_BASE + 9, false);
            }
        }
    }

    // Keep all context menu items in regular (non-bold) weight
    pMenu->SetDefaultItem(-1);

    //Set checked state of plugin command
    ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
    if (plugin != nullptr && plugin->GetAPIVersion() >= 5)
    {
        for (int i = ID_PLUGIN_COMMAND_START; i <= ID_PLUGIN_COMMAND_MAX; i++)
        {
            bool checked = (plugin->IsCommandChecked(i - ID_PLUGIN_COMMAND_START) != 0);
            pMenu->CheckMenuItem(i, MF_BYCOMMAND | (checked ? MF_CHECKED : MF_UNCHECKED));
        }
    }

    ::SendMessage(theApp.m_pMainWnd->GetSafeHwnd(), WM_TASKBAR_MENU_POPED_UP, 0, 0); //Notify main window that the menu has popped up
}

BOOL CTaskBarDlg::PreTranslateMessage(MSG* pMsg)
{
    // TODO: Add specialized code here and/or call the base class
    //Block exiting with Enter and ESC keys (only for messages targeting this dialog)
    if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN)
        && (pMsg->hwnd == m_hWnd || ::IsChild(m_hWnd, pMsg->hwnd)))
        return TRUE;

    if (theApp.m_taskbar_data.show_tool_tip && !m_menu_popuped && IsWindow(m_tool_tips.GetSafeHwnd()))
    {
        if (pMsg->message == WM_RBUTTONDOWN || pMsg->message == WM_RBUTTONUP)
        {
            m_tool_tips.Pop();
            ::ShowWindow(m_tool_tips.GetSafeHwnd(), SW_HIDE);
            m_tool_tips.Activate(FALSE);
        }
        else if (pMsg->message == WM_LBUTTONDOWN || pMsg->message == WM_LBUTTONUP || pMsg->message == WM_LBUTTONDBLCLK || pMsg->message == WM_MBUTTONDOWN)
        {
            m_tool_tips.Pop();
            ::ShowWindow(m_tool_tips.GetSafeHwnd(), SW_HIDE);
        }
        else if (pMsg->message == WM_MOUSEMOVE)
        {
            m_tool_tips.RelayEvent(pMsg);
        }
    }

    if (pMsg->message == WM_KEYDOWN)
    {
        bool ctrl = (GetKeyState(VK_CONTROL) & 0x80);
        bool shift = (GetKeyState(VK_SHIFT) & 0x8000);
        bool alt = (GetKeyState(VK_MENU) & 0x8000);
        ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
        if (plugin != nullptr && plugin->GetAPIVersion() >= 4)
        {
            if (m_clicked_item.PluginItem()->OnKeboardEvent(pMsg->wParam, ctrl, shift, alt, (void*)GetSafeHwnd(), IPluginItem::KF_TASKBAR_WND) != 0)
                return TRUE;
        }
    }

    return CDialogEx::PreTranslateMessage(pMsg);
}

void CTaskBarDlg::OnMouseMove(UINT nFlags, CPoint point)
{
    // TODO: Add message handler code here and/or call default

    CDialogEx::OnMouseMove(nFlags, point);
}

void CTaskBarDlg::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    // TODO: Add message handler code here and/or call default
    if (CheckClickedItem(point) && m_clicked_item.IsPlugin() && m_clicked_item.PluginItem() != nullptr)
    {
        ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
        if (plugin != nullptr && plugin->GetAPIVersion() >= 3)
        {
            if (m_clicked_item.PluginItem()->OnMouseEvent(IPluginItem::MT_DBCLICKED, point.x, point.y, (void*)GetSafeHwnd(), IPluginItem::MF_TASKBAR_WND) != 0)
                return;
        }
    }
    switch (theApp.m_taskbar_data.double_click_action)
    {
    case DoubleClickAction::CONNECTION_INFO:
        SendMessage(WM_COMMAND, ID_NETWORK_INFO);        //Double-click opens the "Connection Details" dialog
        break;
    case DoubleClickAction::HISTORY_TRAFFIC:
        SendMessage(WM_COMMAND, ID_TRAFFIC_HISTORY);        //Double-click opens the "History Traffic Statistics" dialog
        break;
    case DoubleClickAction::SHOW_MORE_INFO:
        PostMessage(WM_COMMAND, ID_SHOW_CPU_MEMORY2);       //Toggle displaying CPU and memory usage
        break;
    case DoubleClickAction::OPTIONS:
        SendMessage(WM_COMMAND, ID_OPTIONS2);       //Double-click opens the "Option Settings" dialog
        break;
    case DoubleClickAction::TASK_MANAGER:
        ShellExecuteW(NULL, _T("open"), (theApp.m_system_dir + L"\\Taskmgr.exe").c_str(), NULL, NULL, SW_NORMAL);       //Open Task Manager
        break;
    case DoubleClickAction::SEPCIFIC_APP:
        ShellExecuteW(NULL, _T("open"), (theApp.m_taskbar_data.double_click_exe).c_str(), NULL, NULL, SW_NORMAL);   //Open the specified program, defaulting to Task Manager
        break;
    default:
        break;
    }
    //CDialogEx::OnLButtonDblClk(nFlags, point);
}

void CTaskBarDlg::OnTimer(UINT_PTR nIDEvent)
{
    // TODO: Add message handler code here and/or call default
    if (nIDEvent == TASKBAR_TIMER)
    {
        if (!m_menu_popuped)
        {
            //Recalculate window width every second
            CalculateWindowSize();
        }
    }

    CDialogEx::OnTimer(nIDEvent);
}

BOOL CTaskBarDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
    // TODO: Add specialized code here and/or call the base class
    UINT uMsg = LOWORD(wParam);
    if (uMsg >= ID_TB_TIP_OPACITY_BASE && uMsg <= ID_TB_TIP_OPACITY_BASE + 9)
    {
        SetTooltipOpacityLive(kTbTipOpacitySteps[uMsg - ID_TB_TIP_OPACITY_BASE]);
        return TRUE;
    }
    if (uMsg >= ID_TB_BACK_OPACITY_BASE && uMsg <= ID_TB_BACK_OPACITY_BASE + 10)
    {
        SetBackOpacityLive(kTbBackOpacitySteps[uMsg - ID_TB_BACK_OPACITY_BASE]);
        return TRUE;
    }
    if (uMsg == ID_SELECT_ALL_CONNECTION || uMsg == ID_SELETE_CONNECTION
        || (uMsg > ID_SELECT_ALL_CONNECTION && uMsg <= ID_SELETE_CONNECTION_MAX)
        || uMsg == 0x7710 || uMsg == 0x7712 || uMsg == 0x7713 || uMsg == 0x7714 || uMsg == 0x7715 || uMsg == 0x7716 || uMsg == ID_DISPLAY_SETTINGS || uMsg == ID_CHANGE_NOTIFY_ICON)
    {
        ::SendMessage(theApp.m_pMainWnd->GetSafeHwnd(), WM_COMMAND, wParam, lParam);    // Forward dynamic/main commands to main window
        return TRUE;
    }

    //Selected a plugin item under "Display Items"
    if (uMsg >= ID_SHOW_PLUGIN_ITEM_START && uMsg <= ID_SHOW_PLUGIN_ITEM_MAX)
    {
        IPluginItem* item = theApp.m_plugins.GetItemByIndex(uMsg - ID_SHOW_PLUGIN_ITEM_START);
        if (item != nullptr)
        {
            bool displayed = theApp.m_taskbar_data.plugin_display_item.Contains(item->GetItemId());
            theApp.m_taskbar_data.plugin_display_item.SetStrContained(item->GetItemId(), !displayed);
            ::PostMessage(theApp.m_pMainWnd->GetSafeHwnd(), WM_REOPEN_TASKBAR_WND, 0, 0);
        }
    }
    //Selected a plugin command
    if (uMsg >= ID_PLUGIN_COMMAND_START && uMsg <= ID_PLUGIN_COMMAND_MAX)
    {
        int index = uMsg - ID_PLUGIN_COMMAND_START;
        if (m_clicked_item.IsPlugin() && m_clicked_item.PluginItem() != nullptr)
        {
            ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
            if (plugin != nullptr && plugin->GetAPIVersion() >= 5)
            {
                plugin->OnPluginCommand(index, (void*)GetSafeHwnd(), nullptr);
            }
        }
    }

    return CDialogEx::OnCommand(wParam, lParam);
}

void CTaskBarDlg::OnPaint()
{
    CPaintDC dc(this); // device context for painting
                       // TODO: Add message handler code here
                       // Do not call CDialogEx::OnPaint() for painting messages

    try
    {
        ShowInfo(&dc);
    }
    catch (CD3D10Exception1& ex)
    {
        DrawCommonHelper::DefaultD2DDrawCommonExceptionHandler{ex}(
            [p_window_support_wrapper = &this->m_taskbar_draw_common_window_support](CHResultException& ex)
            {
                return DrawCommonHelper::HandleIfNeedRecreate(
                    ex,
                    [p_window_support_wrapper]()
                    { p_window_support_wrapper->Get().RequestD3D10Device1Recreate(); });
            });
    }
    catch (CD2D1Exception& ex)
    {
        DrawCommonHelper::DefaultD2DDrawCommonExceptionHandler{ex}(
            [p_device_context_support_wrapper = &this->m_d2d1_device_context_support](CHResultException& ex)
            {
                return DrawCommonHelper::HandleIfD2D1DeviceNeedRecreate(
                    ex,
                    [&]()
                    { p_device_context_support_wrapper->Get().RequestD2D1DeviceRecreate(ex.GetHResult()); });
            });
    }
    catch (CDCompositionException& ex)
    {
        DrawCommonHelper::DefaultD2DDrawCommonExceptionHandler{ex}(
            [p_device_context_support_wrapper = &this->m_d2d1_device_context_support](CHResultException& ex)
            {
                p_device_context_support_wrapper->Get().RequestDCompositionDeviceRecreate(ex.GetHResult());
                return true;
            });
    }
    catch (CHResultException& ex)
    {
        DrawCommonHelper::DefaultD2DDrawCommonExceptionHandler{ex}();
    }
    catch (std::runtime_error& ex)
    {
        auto* log = ex.what();
        CCommon::WriteLog(log, theApp.m_log_path.c_str());
        // Currently the only component that throws exceptions, so attribute all exceptions to it
        DrawCommonHelper::DefaultD2DDrawCommonExceptionHandler::IncreaseErrorCountManually();
        DrawCommonHelper::DefaultD2DDrawCommonExceptionHandler::HandleErrorCountIncrement();
    }

}

void CTaskBarDlg::AddHisToList(CommonDisplayItem item_type, int current_usage_percent)
{
    int& data_count{ m_history_data_count[item_type] };
    std::list<int>& list = m_map_history_data[item_type];
    //Accumulate values at the head of the linked list and compute the average when the count reaches a multiple of TASKBAR_GRAPH_STEP
    if (data_count % TASKBAR_GRAPH_STEP == 0)
    {
        //Calculate average of the previous TASKBAR_GRAPH_STEP accumulated values
        if (!list.empty())
            list.front() /= TASKBAR_GRAPH_STEP;
        //Append new data to the end
        list.push_front(current_usage_percent);
    }
    else
    {
        //Accumulate values at the head of the linked list
        list.front() += current_usage_percent;
    }
    size_t graph_max_length = m_item_rects[item_type].Width();
    //Check whether maximum length is exceeded; if so, remove the data at the tail of the list
    if (list.size() > graph_max_length)
    {
        list.pop_back();
    }
    data_count++;
}

int CTaskBarDlg::CalculateNetspeedPercent(unsigned __int64 net_speed)
{
    int percet = 0;
    unsigned __int64 max_value{ theApp.m_taskbar_data.GetNetspeedFigureMaxValueInBytes() };

    if (net_speed >= max_value)
        percet = 100;
    else if (max_value > 0)
        percet = net_speed * 100 / max_value;
    return percet;
}

bool CTaskBarDlg::CheckClickedItem(CPoint point)
{
    for (const auto& item : m_item_rects)
    {
        if (item.second.PtInRect(point))
        {
            m_clicked_item = item.first;
            return true;
        }
    }
    m_clicked_item = TDI_UP;
    return false;
}

void CTaskBarDlg::TryDrawGraph(IDrawCommon& drawer, const CRect& value_rect, CommonDisplayItem item_type)
{
    std::list<int>& list = m_map_history_data[item_type];
    COLORREF graph_color = theApp.m_taskbar_data.GetUsageGraphColor();
    if (theApp.m_taskbar_data.show_graph_dashed_box)
        drawer.DrawRectOutLine(value_rect, graph_color, 1, true);
    int i{ -1 };
    for (int value : list)
    {
        i++;
        if (i == 0)     //Do not draw data at the head of the list because it is still accumulating and has not been averaged yet
            continue;
        if (i >= value_rect.Width())
            break;
        //Clamp range
        if (value > 100)
            value = 100;
        if (value < 0)
            value = 0;
        //Draw lines from right to left
        CPoint start_point = CPoint(value_rect.right - i, value_rect.bottom);
        int height = value * value_rect.Height() / 100;
        drawer.DrawLine(start_point, height, graph_color);
    }
}

void CTaskBarDlg::OnClose()
{
    // TODO: Add message handler code here and/or call default
    ::SendMessage(theApp.m_pMainWnd->GetSafeHwnd(), WM_TASKBAR_WND_CLOSED, 0, 0);

    CDialogEx::OnClose();
}

void CTaskBarDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
    // TODO: Add message handler code here and/or call default
    if (CheckClickedItem(point) && m_clicked_item.IsPlugin() && m_clicked_item.PluginItem() != nullptr)
    {
        ITMPlugin* plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
        if (plugin != nullptr && plugin->GetAPIVersion() >= 3)
        {
            if (m_clicked_item.PluginItem()->OnMouseEvent(IPluginItem::MT_LCLICKED, point.x, point.y, (void*)GetSafeHwnd(), IPluginItem::MF_TASKBAR_WND) != 0)
                return;
        }
    }

    CDialogEx::OnLButtonUp(nFlags, point);
}

afx_msg LRESULT CTaskBarDlg::OnExitmenuloop(WPARAM wParam, LPARAM lParam)
{
    m_menu_popuped = false;
    if (::IsWindow(m_tool_tips.GetSafeHwnd()))
        m_tool_tips.Activate(TRUE);
    return 0;
}


afx_msg LRESULT CTaskBarDlg::OnTabletQuerysystemgesturestatus(WPARAM wParam, LPARAM lParam)
{
    return 0;
}


BOOL CTaskBarDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
    if (zDelta >= 120 || zDelta <= -120)
    {
        CPoint point = pt;
        ScreenToClient(&point);
        ITMPlugin* plugin{};
        bool is_plugin_item_clicked = (CheckClickedItem(point) && m_clicked_item.IsPlugin() && m_clicked_item.PluginItem() != nullptr);
        if (is_plugin_item_clicked)
        {
            plugin = theApp.m_plugins.GetPluginByItem(m_clicked_item.PluginItem());
            if (plugin != nullptr && plugin->GetAPIVersion() >= 3)
            {
                IPluginItem::MouseEventType type;
                if (zDelta > 0)
                    type = IPluginItem::MT_WHEEL_UP;
                else
                    type = IPluginItem::MT_WHEEL_DOWN;
                if (m_clicked_item.PluginItem()->OnMouseEvent(type, point.x, point.y, (void*)GetSafeHwnd(), IPluginItem::MF_TASKBAR_WND) != 0)
                    return TRUE;
            }
        }
    }

    return CDialogEx::OnMouseWheel(nFlags, zDelta, pt);
}
