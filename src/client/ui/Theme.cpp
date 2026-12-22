#include "Theme.h"

#include <algorithm>

namespace vw::client::ui {

const Theme kThemes[kThemeCount] = {
    // the default dark blue scheme from the design plan
    {.name = "Void",
     .accent = IM_COL32(61, 184, 255, 255),
     .text = IM_COL32(230, 237, 247, 255),
     .dim = IM_COL32(125, 135, 158, 255),
     .good = IM_COL32(90, 230, 120, 255),
     .bad = IM_COL32(255, 80, 80, 255),
     .energy = IM_COL32(255, 210, 80, 255),
     .voidColor = IM_COL32(255, 64, 140, 255),
     .shard = IM_COL32(190, 130, 255, 255),
     .window = {0.045f, 0.055f, 0.085f, 1.0f},
     .frame = {0.08f, 0.1f, 0.15f, 1.0f},
     .button = {0.11f, 0.15f, 0.23f, 1.0f},
     .backdrop = {IM_COL32(10, 14, 26, 255), IM_COL32(18, 10, 28, 255), IM_COL32(4, 4, 8, 255), IM_COL32(4, 6, 12, 255)},
     .borderAlpha = 0.28f,
     .frameBorder = 0.0f},
    // warm military console
    {.name = "Amber",
     .accent = IM_COL32(255, 176, 56, 255),
     .text = IM_COL32(242, 232, 210, 255),
     .dim = IM_COL32(150, 136, 112, 255),
     .good = IM_COL32(150, 220, 90, 255),
     .bad = IM_COL32(255, 86, 64, 255),
     .energy = IM_COL32(255, 214, 96, 255),
     .voidColor = IM_COL32(255, 64, 140, 255),
     .shard = IM_COL32(200, 140, 255, 255),
     .window = {0.07f, 0.06f, 0.04f, 1.0f},
     .frame = {0.13f, 0.11f, 0.07f, 1.0f},
     .button = {0.19f, 0.15f, 0.09f, 1.0f},
     .backdrop = {IM_COL32(24, 18, 8, 255), IM_COL32(30, 14, 10, 255), IM_COL32(6, 5, 3, 255), IM_COL32(10, 8, 4, 255)},
     .borderAlpha = 0.3f,
     .frameBorder = 0.0f},
    // cold winter steel with a teal accent
    {.name = "Frost",
     .accent = IM_COL32(96, 226, 200, 255),
     .text = IM_COL32(232, 242, 246, 255),
     .dim = IM_COL32(128, 148, 158, 255),
     .good = IM_COL32(110, 230, 140, 255),
     .bad = IM_COL32(255, 96, 96, 255),
     .energy = IM_COL32(255, 210, 80, 255),
     .voidColor = IM_COL32(255, 64, 140, 255),
     .shard = IM_COL32(190, 130, 255, 255),
     .window = {0.06f, 0.08f, 0.1f, 1.0f},
     .frame = {0.1f, 0.13f, 0.16f, 1.0f},
     .button = {0.13f, 0.18f, 0.21f, 1.0f},
     .backdrop = {IM_COL32(14, 22, 28, 255), IM_COL32(10, 18, 26, 255), IM_COL32(4, 6, 8, 255), IM_COL32(6, 10, 12, 255)},
     .borderAlpha = 0.3f,
     .frameBorder = 0.0f},
    // black panels, white text, yellow accent and visible frames: low vision, bright sunlight
    {.name = "High contrast",
     .accent = IM_COL32(255, 222, 0, 255),
     .text = IM_COL32(255, 255, 255, 255),
     .dim = IM_COL32(200, 200, 200, 255),
     .good = IM_COL32(0, 255, 110, 255),
     .bad = IM_COL32(255, 70, 70, 255),
     .energy = IM_COL32(255, 222, 0, 255),
     .voidColor = IM_COL32(255, 90, 170, 255),
     .shard = IM_COL32(210, 160, 255, 255),
     .window = {0.0f, 0.0f, 0.0f, 1.0f},
     .frame = {0.1f, 0.1f, 0.1f, 1.0f},
     .button = {0.16f, 0.16f, 0.16f, 1.0f},
     .backdrop = {IM_COL32(0, 0, 0, 255), IM_COL32(0, 0, 0, 255), IM_COL32(0, 0, 0, 255), IM_COL32(0, 0, 0, 255)},
     .borderAlpha = 0.9f,
     .frameBorder = 1.0f},
};

namespace {

int current = 0;
float opacity = 0.92f;

ImVec4 lerp(ImVec4 a, ImVec4 b, float t) {
    return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t};
}

ImVec4 alpha(ImVec4 c, float a) {
    return {c.x, c.y, c.z, a};
}

} // namespace

const Theme& theme() {
    return kThemes[current];
}

int themeIndex() {
    return current;
}

float panelOpacity() {
    return opacity;
}

ImU32 mix(ImU32 a, ImU32 b, float t) {
    return ImGui::ColorConvertFloat4ToU32(lerp(ImGui::ColorConvertU32ToFloat4(a), ImGui::ColorConvertU32ToFloat4(b), t));
}

void setTheme(int index, float panelAlpha) {
    current = std::clamp(index, 0, kThemeCount - 1);
    opacity = std::clamp(panelAlpha, 0.5f, 1.0f);
    const Theme& t = theme();
    kAccent = t.accent;
    kVoid = t.voidColor;
    kEnergy = t.energy;
    kShard = t.shard;
    kGood = t.good;
    kBad = t.bad;
    kDim = t.dim;
    kText = t.text;
    const ImU32 button = ImGui::ColorConvertFloat4ToU32(t.button);
    kSelected = mix(button, t.accent, 0.55f);
    kSelectedDim = (mix(button, t.accent, 0.3f) & ~IM_COL32_A_MASK) | IM_COL32(0, 0, 0, 210);
}

void buildStyle(ImGuiStyle& style) {
    const Theme& t = theme();
    const ImVec4 accent = ImGui::ColorConvertU32ToFloat4(t.accent);
    const ImVec4 text = ImGui::ColorConvertU32ToFloat4(t.text);
    const ImVec4 hover = lerp(t.button, accent, 0.4f);
    style.FrameBorderSize = t.frameBorder;
    style.WindowBorderSize = t.frameBorder > 0.0f ? 2.0f : 1.0f;
    ImVec4* c = style.Colors;
    c[ImGuiCol_Text] = text;
    c[ImGuiCol_TextDisabled] = ImGui::ColorConvertU32ToFloat4(t.dim);
    c[ImGuiCol_WindowBg] = alpha(t.window, opacity);
    c[ImGuiCol_ChildBg] = {0.0f, 0.0f, 0.0f, 0.0f};
    c[ImGuiCol_PopupBg] = alpha(lerp(t.window, t.frame, 0.3f), 0.97f);
    c[ImGuiCol_Border] = alpha(accent, t.borderAlpha);
    c[ImGuiCol_BorderShadow] = {0.0f, 0.0f, 0.0f, 0.0f};
    c[ImGuiCol_FrameBg] = t.frame;
    c[ImGuiCol_FrameBgHovered] = lerp(t.frame, accent, 0.15f);
    c[ImGuiCol_FrameBgActive] = lerp(t.frame, accent, 0.28f);
    c[ImGuiCol_TitleBg] = lerp(t.window, t.frame, 0.4f);
    c[ImGuiCol_TitleBgActive] = lerp(t.frame, accent, 0.18f);
    c[ImGuiCol_TitleBgCollapsed] = t.window;
    c[ImGuiCol_Button] = t.button;
    c[ImGuiCol_ButtonHovered] = hover;
    c[ImGuiCol_ButtonActive] = lerp(t.button, accent, 0.7f);
    c[ImGuiCol_Header] = lerp(t.frame, accent, 0.25f);
    c[ImGuiCol_HeaderHovered] = hover;
    c[ImGuiCol_HeaderActive] = lerp(t.button, accent, 0.7f);
    c[ImGuiCol_CheckMark] = accent;
    c[ImGuiCol_SliderGrab] = accent;
    c[ImGuiCol_SliderGrabActive] = lerp(accent, text, 0.4f);
    c[ImGuiCol_Separator] = alpha(accent, t.borderAlpha * 0.8f);
    c[ImGuiCol_SeparatorHovered] = alpha(accent, 0.6f);
    c[ImGuiCol_SeparatorActive] = accent;
    c[ImGuiCol_ResizeGrip] = alpha(accent, 0.2f);
    c[ImGuiCol_ResizeGripHovered] = alpha(accent, 0.6f);
    c[ImGuiCol_ResizeGripActive] = accent;
    c[ImGuiCol_Tab] = lerp(t.window, t.button, 0.6f);
    c[ImGuiCol_TabHovered] = hover;
    c[ImGuiCol_TabSelected] = lerp(t.button, accent, 0.45f);
    c[ImGuiCol_TabSelectedOverline] = accent;
    c[ImGuiCol_TabDimmed] = c[ImGuiCol_Tab];
    c[ImGuiCol_TabDimmedSelected] = lerp(t.button, accent, 0.3f);
    c[ImGuiCol_ScrollbarBg] = alpha(t.window, 0.5f);
    c[ImGuiCol_ScrollbarGrab] = lerp(t.button, text, 0.15f);
    c[ImGuiCol_ScrollbarGrabHovered] = hover;
    c[ImGuiCol_ScrollbarGrabActive] = accent;
    c[ImGuiCol_PlotHistogram] = accent;
    c[ImGuiCol_PlotLines] = accent;
    c[ImGuiCol_TableHeaderBg] = lerp(t.window, t.button, 0.6f);
    c[ImGuiCol_TableBorderStrong] = alpha(accent, t.borderAlpha);
    c[ImGuiCol_TableBorderLight] = alpha(text, 0.08f);
    c[ImGuiCol_TableRowBgAlt] = {1.0f, 1.0f, 1.0f, 0.03f};
    c[ImGuiCol_TextSelectedBg] = alpha(accent, 0.35f);
    c[ImGuiCol_NavCursor] = accent;
    c[ImGuiCol_ModalWindowDimBg] = {0.0f, 0.0f, 0.0f, 0.55f};
}

} // namespace vw::client::ui
