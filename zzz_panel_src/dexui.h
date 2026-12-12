#pragma once
#include "imgui.h"

// ============================================================
// DEX-style UI widgets — section icon rail, section header,
// pill toggle, section title block. Shared by menu.cpp and
// dex_explorer.cpp so both windows share the same language.
// ============================================================
namespace DexUI {

// ---- Icon rail (left side of the window) ------------------
// Draw one icon button. Returns true when clicked.
//   active   : highlight state
//   size     : square size (e.g. 42)
inline bool RailButton(const char* icon_utf8, const char* tooltip, bool active, float size) {
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.5f, 0.5f));
    if (active) {
        ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.130f, 0.545f, 0.510f, 1.00f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.220f, 0.850f, 0.780f, 1.00f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(0.220f, 0.850f, 0.780f, 1.00f));
    }
    bool pressed = ImGui::Button(icon_utf8, ImVec2(size, size));
    if (active) ImGui::PopStyleColor(3);
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", tooltip);
    ImGui::PopStyleVar(3);
    return pressed;
}

// Vertical icon rail. Returns the selected index (same as passed-in
// `current` unless a button was clicked). Height = rail height.
inline int IconRail(int current, int count,
                    const char* const icons[], const char* const tips[],
                    const char* str_id, float width = 64.0f, float height = 0.0f) {
    ImGui::BeginChild(str_id, ImVec2(width, height), ImGuiChildFlags_Borders,
                      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    float btn = width - 18.0f;
    for (int i = 0; i < count; ++i) {
        if (i > 0) ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 6.0f);
        // center horizontally: rail width - button
        float x = (width - btn) * 0.5f;
        ImGui::SetCursorPosX(x);
        if (RailButton(icons[i], tips[i], i == current, btn)) current = i;
    }
    ImGui::Dummy(ImVec2(0, 4)); // bottom padding
    ImGui::EndChild();
    return current;
}

// ---- Section header (top of each content pane) -------------
inline void SectionHeader(const char* title, const char* subtitle) {
    ImGui::TextColored(ImVec4(0.92f, 0.94f, 0.96f, 1.0f), "%s", title);
    if (subtitle && *subtitle) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.50f, 0.55f, 0.60f, 1.0f), "— %s", subtitle);
    }
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
}

// ---- Pill toggle (compact modern checkbox) ----------------
inline bool PillToggle(const char* label, bool* v) {
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 12.0f);
    bool c = ImGui::Checkbox(label, v);
    ImGui::PopStyleVar();
    return c;
}

// ---- Key-name helper shared by HotkeyWidget/labels ---------
inline void KeyName(int vk, char* out, size_t cap) {
    if (vk == 0) { snprintf(out, cap, "[Unbound]"); return; }
    if (vk == VK_SHIFT || vk == VK_LSHIFT)          snprintf(out, cap, "LShift");
    else if (vk == VK_RSHIFT)                        snprintf(out, cap, "RShift");
    else if (vk == VK_CONTROL || vk == VK_LCONTROL)  snprintf(out, cap, "LCtrl");
    else if (vk == VK_RCONTROL)                      snprintf(out, cap, "RCtrl");
    else if (vk == VK_MENU || vk == VK_LMENU)       snprintf(out, cap, "LAlt");
    else if (vk == VK_RMENU)                         snprintf(out, cap, "RAlt");
    else if (vk >= 'A' && vk <= 'Z')                 snprintf(out, cap, "%c", vk);
    else if (vk >= '0' && vk <= '9')                 snprintf(out, cap, "%c", vk);
    else if (vk >= VK_F1 && vk <= VK_F12)            snprintf(out, cap, "F%d", vk - VK_F1 + 1);
    else if (vk == VK_SPACE)                         snprintf(out, cap, "Space");
    else if (vk == VK_INSERT)                        snprintf(out, cap, "Insert");
    else if (vk == VK_HOME)                          snprintf(out, cap, "Home");
    else if (vk == VK_DELETE)                        snprintf(out, cap, "Delete");
    else if (vk == VK_END)                           snprintf(out, cap, "End");
    else if (vk == VK_PRIOR)                         snprintf(out, cap, "PgUp");
    else if (vk == VK_NEXT)                          snprintf(out, cap, "PgDn");
    else if (vk == VK_UP)                            snprintf(out, cap, "Up");
    else if (vk == VK_DOWN)                          snprintf(out, cap, "Down");
    else                                             snprintf(out, cap, "VK_%02X", vk);
}

} // namespace DexUI
