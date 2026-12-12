#pragma once
#include "imgui.h"

// ============================================================
// DEX-style theme — dark glass UI, cyan/teal accent, thin frames
// Modeled after Dex Explorer / modern Roblox script UIs.
// ============================================================
namespace Theme {

inline void Apply() {
    ImGuiStyle& s = ImGui::GetStyle();
    // Geometry — tight, modern
    s.WindowPadding     = ImVec2(12, 10);
    s.FramePadding      = ImVec2(8, 5);
    s.ItemSpacing       = ImVec2(8, 6);
    s.ItemInnerSpacing  = ImVec2(6, 4);
    s.ScrollbarSize     = 11.0f;
    s.GrabMinSize       = 9.0f;
    s.WindowRounding    = 6.0f;
    s.ChildRounding     = 5.0f;
    s.FrameRounding     = 4.0f;
    s.PopupRounding     = 5.0f;
    s.ScrollbarRounding = 5.0f;
    s.GrabRounding      = 4.0f;
    s.TabRounding       = 4.0f;
    s.WindowBorderSize  = 1.0f;
    s.ChildBorderSize   = 1.0f;
    s.FrameBorderSize   = 0.0f;
    s.WindowTitleAlign  = ImVec2(0.5f, 0.5f);
    s.SeparatorTextBorderSize = 2.0f;

    ImVec4* c = s.Colors;
    // Base: deep slate/near-black glass
    c[ImGuiCol_Text]                 = ImVec4(0.92f, 0.94f, 0.96f, 1.00f);
    c[ImGuiCol_TextDisabled]         = ImVec4(0.50f, 0.55f, 0.60f, 1.00f);
    c[ImGuiCol_WindowBg]             = ImVec4(0.059f, 0.063f, 0.078f, 0.96f); // #0F1014
    c[ImGuiCol_ChildBg]              = ImVec4(0.047f, 0.051f, 0.063f, 1.00f);
    c[ImGuiCol_PopupBg]              = ImVec4(0.070f, 0.075f, 0.090f, 0.99f);
    c[ImGuiCol_Border]               = ImVec4(0.160f, 0.180f, 0.220f, 0.60f);
    c[ImGuiCol_BorderShadow]         = ImVec4(0.000f, 0.000f, 0.000f, 0.00f);
    c[ImGuiCol_FrameBg]              = ImVec4(0.118f, 0.125f, 0.153f, 1.00f); // #1E2027
    c[ImGuiCol_FrameBgHovered]       = ImVec4(0.157f, 0.168f, 0.204f, 1.00f);
    c[ImGuiCol_FrameBgActive]        = ImVec4(0.184f, 0.198f, 0.240f, 1.00f);
    c[ImGuiCol_TitleBg]              = ImVec4(0.043f, 0.047f, 0.059f, 1.00f);
    c[ImGuiCol_TitleBgActive]        = ImVec4(0.055f, 0.063f, 0.082f, 1.00f);
    c[ImGuiCol_TitleBgCollapsed]     = ImVec4(0.043f, 0.047f, 0.059f, 0.60f);
    // Accent — DEX teal/cyan
    c[ImGuiCol_CheckMark]            = ImVec4(0.220f, 0.850f, 0.780f, 1.00f); // #38DCC7
    c[ImGuiCol_SliderGrab]           = ImVec4(0.200f, 0.760f, 0.700f, 1.00f);
    c[ImGuiCol_SliderGrabActive]     = ImVec4(0.280f, 0.950f, 0.860f, 1.00f);
    c[ImGuiCol_Button]               = ImVec4(0.145f, 0.160f, 0.196f, 1.00f);
    c[ImGuiCol_ButtonHovered]        = ImVec4(0.130f, 0.545f, 0.510f, 1.00f); // #218B82
    c[ImGuiCol_ButtonActive]         = ImVec4(0.200f, 0.850f, 0.780f, 1.00f);
    c[ImGuiCol_Header]               = ImVec4(0.125f, 0.135f, 0.168f, 1.00f);
    c[ImGuiCol_HeaderHovered]        = ImVec4(0.130f, 0.545f, 0.510f, 0.85f);
    c[ImGuiCol_HeaderActive]         = ImVec4(0.220f, 0.850f, 0.780f, 1.00f);
    c[ImGuiCol_Separator]            = ImVec4(0.170f, 0.190f, 0.230f, 0.60f);
    c[ImGuiCol_SeparatorHovered]     = ImVec4(0.220f, 0.850f, 0.780f, 0.60f);
    c[ImGuiCol_SeparatorActive]      = ImVec4(0.220f, 0.850f, 0.780f, 1.00f);
    c[ImGuiCol_ResizeGrip]           = ImVec4(0.220f, 0.850f, 0.780f, 0.20f);
    c[ImGuiCol_ResizeGripHovered]    = ImVec4(0.220f, 0.850f, 0.780f, 0.67f);
    c[ImGuiCol_ResizeGripActive]     = ImVec4(0.220f, 0.850f, 0.780f, 0.95f);
    c[ImGuiCol_Tab]                  = ImVec4(0.075f, 0.082f, 0.102f, 1.00f);
    c[ImGuiCol_TabHovered]           = ImVec4(0.130f, 0.545f, 0.510f, 0.80f);
    c[ImGuiCol_TabSelected]          = ImVec4(0.125f, 0.335f, 0.312f, 1.00f);
    c[ImGuiCol_TabDimmed]            = ImVec4(0.075f, 0.082f, 0.102f, 0.80f);
    c[ImGuiCol_TabDimmedSelected]    = ImVec4(0.110f, 0.280f, 0.260f, 1.00f);
    c[ImGuiCol_PlotLines]            = ImVec4(0.220f, 0.850f, 0.780f, 1.00f);
    c[ImGuiCol_PlotLinesHovered]     = ImVec4(0.400f, 0.950f, 0.870f, 1.00f);
    c[ImGuiCol_PlotHistogram]        = ImVec4(0.130f, 0.545f, 0.510f, 1.00f);
    c[ImGuiCol_PlotHistogramHovered] = ImVec4(0.220f, 0.850f, 0.780f, 1.00f);
    c[ImGuiCol_TableHeaderBg]        = ImVec4(0.086f, 0.094f, 0.118f, 1.00f);
    c[ImGuiCol_TableBorderStrong]    = ImVec4(0.170f, 0.190f, 0.230f, 1.00f);
    c[ImGuiCol_TableBorderLight]     = ImVec4(0.140f, 0.155f, 0.190f, 0.60f);
    c[ImGuiCol_TableRowBg]           = ImVec4(0.000f, 0.000f, 0.000f, 0.00f);
    c[ImGuiCol_TableRowBgAlt]        = ImVec4(1.000f, 1.000f, 1.000f, 0.035f);
    c[ImGuiCol_TextSelectedBg]       = ImVec4(0.130f, 0.545f, 0.510f, 0.43f);
    c[ImGuiCol_DragDropTarget]       = ImVec4(0.220f, 0.850f, 0.780f, 0.90f);
    c[ImGuiCol_NavCursor]            = ImVec4(0.220f, 0.850f, 0.780f, 0.70f);
    // Scrollbar — slim dark w/ accent grab
    c[ImGuiCol_ScrollbarBg]          = ImVec4(0.051f, 0.055f, 0.070f, 0.60f);
    c[ImGuiCol_ScrollbarGrab]        = ImVec4(0.160f, 0.175f, 0.215f, 1.00f);
    c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.200f, 0.220f, 0.270f, 1.00f);
    c[ImGuiCol_ScrollbarGrabActive]  = ImVec4(0.220f, 0.850f, 0.780f, 0.80f);
    c[ImGuiCol_ModalWindowDimBg]     = ImVec4(0.000f, 0.000f, 0.000f, 0.55f);
}

// Accent helpers
inline ImVec4 Accent()  { return ImVec4(0.220f, 0.850f, 0.780f, 1.00f); } // teal
inline ImVec4 Accent2() { return ImVec4(0.565f, 0.430f, 0.980f, 1.00f); } // violet
inline ImVec4 Warn()   { return ImVec4(0.980f, 0.730f, 0.240f, 1.00f); } // amber
inline ImVec4 Danger() { return ImVec4(0.960f, 0.310f, 0.310f, 1.00f); } // red
inline ImVec4 Muted()  { return ImVec4(0.500f, 0.550f, 0.600f, 1.00f); }
inline ImVec4 Ok()     { return ImVec4(0.420f, 0.850f, 0.450f, 1.00f); } // green

} // namespace Theme
