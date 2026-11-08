#pragma once

#include <imgui.h>

namespace vw::client::ui {

// Colour scheme of the interface. The palette below is rewritten by setTheme(), so widgets read it every frame.
struct Theme {
    const char* name;
    ImU32 accent;
    ImU32 text;
    ImU32 dim;
    ImU32 good;
    ImU32 bad;
    ImU32 energy;
    ImU32 voidColor;
    ImU32 shard;
    ImVec4 window; // panels and windows (alpha is the panel opacity setting)
    ImVec4 frame;  // inputs, list boxes
    ImVec4 button;
    ImU32 backdrop[4]; // menu background gradient: top-left, top-right, bottom-right, bottom-left
    float borderAlpha;
    float frameBorder; // 0 or 1 px around inputs and buttons
};

inline constexpr int kThemeCount = 4;
extern const Theme kThemes[kThemeCount];

inline ImU32 kAccent = IM_COL32(61, 184, 255, 255);
inline ImU32 kVoid = IM_COL32(255, 64, 140, 255);
inline ImU32 kEnergy = IM_COL32(255, 210, 80, 255);
inline ImU32 kShard = IM_COL32(190, 130, 255, 255);
inline ImU32 kGood = IM_COL32(90, 230, 120, 255);
inline ImU32 kBad = IM_COL32(255, 80, 80, 255);
inline ImU32 kDim = IM_COL32(125, 135, 158, 255);
inline ImU32 kText = IM_COL32(220, 228, 240, 255);
inline ImU32 kSelected = IM_COL32(40, 110, 160, 255);   // pressed toggles, open tabs
inline ImU32 kSelectedDim = IM_COL32(30, 70, 105, 200); // current menu item

const Theme& theme();
int themeIndex();
float panelOpacity();
void setTheme(int index, float opacity);
void buildStyle(ImGuiStyle& style);
ImU32 mix(ImU32 a, ImU32 b, float t);

} // namespace vw::client::ui
