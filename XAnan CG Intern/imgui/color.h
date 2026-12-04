#pragma once
#include "imgui.h"

namespace colors {
    // PurpleWIN — midnight graphite with restrained violet accents.
    inline ImVec4 general_color = ImColor(151, 105, 255, 255);
    inline ImVec4 main_color = ImColor(13, 14, 21, 255);
    inline ImVec4 lite_color = ImColor(20, 21, 31, 255);
    inline ImVec4 gray_color = ImColor(34, 35, 49, 255);
    inline ImVec4 Tab_Child = ImColor(16, 17, 26, 255);
    inline ImVec4 Tab_Border = ImColor(43, 42, 61, 255);

    inline ImVec4 Tab_Selected = ImColor(151, 105, 255, 255);
    inline ImVec4 Tab_Hovered = ImColor(185, 164, 255, 255);
    inline ImVec4 Tab = ImColor(132, 133, 153, 255);

    inline ImVec4 Checkbox = ImColor(29, 30, 43, 255);
    inline ImVec4 Checkbox_Hovered = ImColor(43, 39, 61, 255);
    inline ImVec4 Checkbox_Active = ImColor(151, 105, 255, 255);

    inline ImVec4 Car_Slider = ImColor(151, 105, 255, 255);
    inline ImVec4 Car_Slider_Hovered = ImColor(169, 132, 255, 255);
    inline ImVec4 Car_Slider_Active = ImColor(184, 153, 255, 255);

    inline ImVec4 Slider = ImColor(28, 29, 42, 255);
    inline ImVec4 Slider_Hovered = ImColor(39, 39, 57, 255);
    inline ImVec4 Slider_Active = ImColor(48, 43, 69, 255);

    inline ImVec4 Circle_Slider = ImColor(244, 240, 255, 255);
    inline ImVec4 Circle_SliderHovered = ImColor(255, 255, 255, 255);
    inline ImVec4 Circle_SliderActive = ImColor(255, 255, 255, 255);

    inline ImVec4 Combo = ImColor(25, 26, 38, 255);
    inline ImVec4 Combo_Hovered = ImColor(37, 36, 54, 255);
    inline ImVec4 Combo_Active = ImColor(45, 40, 66, 255);

    inline ImVec4 InputText = ImColor(22, 23, 34, 255);
    inline ImVec4 InputText_Hovered = ImColor(34, 33, 50, 255);
    inline ImVec4 InputText_Active = ImColor(43, 38, 64, 255);

    inline ImVec4 Button = ImColor(34, 31, 49, 255);
    inline ImVec4 Button_Hovered = ImColor(53, 43, 78, 255);
    inline ImVec4 Button_Active = ImColor(72, 53, 108, 255);

    inline ImVec4 Selectable_Hovered = ImColor(151, 105, 255, 110);
    inline ImVec4 Selectable_Active = ImColor(151, 105, 255, 180);
    inline ImVec4 Picker_Active = ImColor(24, 23, 37, 255);

    inline ImVec4 Text = ImColor(151, 153, 174, 255);
    inline ImVec4 Text_Hovered = ImColor(218, 215, 237, 255);
    inline ImVec4 Text_Active = ImColor(247, 245, 255, 255);
    inline ImVec4 CheckMark = ImColor(255, 255, 255, 255);
    inline ImVec4 Transparent = ImColor(0, 0, 0, 0);
    inline ImVec4 tab_tooltip = ImColor(190, 186, 212, 255);
    inline ImVec4 keybind_background = ImColor(25, 25, 38, 255);
    inline ImVec4 keybind_border = ImColor(54, 48, 76, 255);
}
