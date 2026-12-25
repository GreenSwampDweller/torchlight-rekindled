#pragma once

#include "formats/cegui.h"

#include <string>

namespace tl::render {

// GuiLook's PC text widgets default to centred; the console widgets default to top.
inline int cegui_vertical_text_alignment(const tl::formats::GuiWindow& window) {
    const bool pc_text = window.type == "GuiLook/StaticText" ||
                         window.type == "GuiLook/StaticTextOutline";
    const std::string format = window.property("VertFormatting", pc_text ? "CentreAligned" : "");
    if (format.find("Centre") != std::string::npos) return 1;
    if (format.find("Bottom") != std::string::npos) return 2;
    return 0;
}

}  // namespace tl::render
