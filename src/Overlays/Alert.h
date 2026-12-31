#pragma once

#include <LVUI/Button.h>
#include <LVUI/ColorSource.h>
#include <LVUI/Text.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace lvui {

enum class AlertShape { rounded, cylinder };

struct AlertTypography final {
    double font_size=13, line_height=13;
    unsigned font_weight=500;
    friend bool operator==(const AlertTypography&,const AlertTypography&)=default;
};
[[nodiscard]] inline bool valid_alert_typography(const std::optional<AlertTypography>& value) noexcept {
    if(!value)return true;
    return std::isfinite(value->font_size)&&value->font_size>=1&&value->font_size<=256&&
        std::isfinite(value->line_height)&&value->line_height>=0&&value->line_height<=8192&&
        (value->font_weight==400||value->font_weight==500||value->font_weight==600||value->font_weight==700);
}

struct AlertPalette final {
    StyleColor frame{figma_defaults::panel_surface_solid};
    StyleColor backdrop{0, 0, 0, .4};
    StyleColor border{1, 1, 1, .2};
    StyleColor title{figma_defaults::text_title_header_color};
    StyleColor description{figma_defaults::text_body_color};
    StyleColor divider{figma_defaults::material_alert_divider};
    friend bool operator==(const AlertPalette&, const AlertPalette&) = default;
};

struct AlertLayoutMetrics final {
    double action_horizontal_inset=12,action_gap=8,action_height=32,tertiary_action_height=32;
    double three_top_spacing=0,three_bottom_spacing=12,action_vertical_gap=8,two_top_spacing=0,bottom_spacing=12;
    double rounded_radius_fraction=.4;
    // The separator is separate from the surrounding card border.
    double divider_thickness=0;
    friend bool operator==(const AlertLayoutMetrics&,const AlertLayoutMetrics&)=default;
};

struct AlertConfiguration final {
    std::string title, description, message, accessibility_name = "Alert";
    std::array<std::string, 3> action_text;
    std::array<bool, 3> action_enabled{true, true, true};
    unsigned action_count = 0; // Zero selects a count from the supplied labels.
    std::optional<bool> secondary_destructive;
    std::optional<StyleColor> primary_color;
    bool show_icon = true, dismiss_on_background = false, dismiss_on_escape = false;
    bool motion_enabled = true, glass_enabled = false, shadow_enabled = true;
    double minimum_width = 0, maximum_width = 500, preferred_width = 256, side_padding = 24;
    double content_top = 16, content_bottom = 16, text_padding = 16, icon_spacing = 8, text_spacing = 6;
    double icon_extent = 44, corner_radius = 12, border_width = 1, blur_radius = 28;
    double enter_duration_ms = 420, exit_duration_ms = 150, overshoot = 1.45, initial_scale = .92;
    AlertShape shape = AlertShape::rounded;
    AlertPalette palette;
    AlertLayoutMetrics metrics;
    std::string fallback_action="Button";
    friend bool operator==(const AlertConfiguration&, const AlertConfiguration&) = default;
};

struct AlertRect final {
    double x = 0, y = 0, width = 0, height = 0;
    friend bool operator==(const AlertRect&, const AlertRect&) = default;
};

struct AlertAction final {
    std::string_view text;
    bool visible = false, enabled = false, destructive = false;
    ButtonTone tone = ButtonTone::normal;
};

// Child rectangles are local to the centered frame. Text heights are measured
// by the host using the width and fonts selected by the application adapter.
struct AlertLayout final {
    AlertRect frame, icon, title, description, divider;
    std::array<AlertRect, 3> actions;
    double radius = 0;
};

} // namespace lvui
