#include <LVUI/NativeAlert.h>
#include <iiGUI/AlertModel.h>
namespace lvui::native {using AlertModel=ii::gui::BasicAlert<AlertModelPolicy>;}

#include <cmath>
#include <limits>
#include <stdexcept>

namespace {
void require(bool value, const char* message) { if (!value) throw std::runtime_error(message); }
}

int main() {
    require(lvui::valid_alert_typography(lvui::AlertTypography{19,20,600}) &&
            !lvui::valid_alert_typography(lvui::AlertTypography{-1,20,600}) &&
            !lvui::valid_alert_typography(lvui::AlertTypography{19,20,450}),
            "Alert typography validation accepted an invalid style");
    lvui::native::AlertModel alert;
    auto config = alert.configuration();
    require(alert.action_count() == 1 && alert.action(0).text == "Button" &&
            alert.action(0).tone == lvui::ButtonTone::primary,
            "Alert default action changed");
    config.title = "Title"; config.message = "Description";
    config.action_text = {"Apply", "Cancel", ""};
    require(alert.set_configuration(config) && alert.action_count() == 2 &&
            alert.description() == "Description", "Alert did not derive its content or action count");
    auto layout = alert.layout(800, 600, 17, 26);
    require(layout && layout->frame == lvui::AlertRect{272, 211.5, 256, 177} &&
            layout->icon == lvui::AlertRect{106, 16, 44, 44} &&
            layout->title == lvui::AlertRect{16, 68, 224, 17} &&
            layout->description == lvui::AlertRect{16, 91, 224, 26} &&
            layout->divider == lvui::AlertRect{16, 133, 224, 0} &&
            layout->actions[1] == lvui::AlertRect{12, 133, 112, 32} &&
            layout->actions[0] == lvui::AlertRect{132, 133, 112, 32} &&
            layout->radius == 12, "Two-action alert geometry changed");
    config.action_text[2] = "Later";
    require(alert.set_configuration(config) && alert.action_count() == 3 &&
            alert.action(1).destructive && alert.action(1).tone == lvui::ButtonTone::normal,
            "Three-action alert did not select the default destructive secondary action");
    layout = alert.layout(800, 600, 17, 26);
    require(layout && layout->frame.height == 257 && layout->divider == lvui::AlertRect{0, 133, 256, 0} &&
            layout->actions[0] == lvui::AlertRect{12, 133, 232, 32} &&
            layout->actions[1] == lvui::AlertRect{12, 173, 232, 32} &&
            layout->actions[2] == lvui::AlertRect{12, 213, 232, 32},
            "Three-action alert geometry changed");
    config.action_count = 1; config.action_text[0].clear(); config.show_icon = false;
    config.description = "Override"; config.shape = lvui::AlertShape::cylinder;
    require(alert.set_configuration(config) && alert.action_count() == 1 && alert.description() == "Override" &&
            alert.action(0).text == "Button" && !alert.action(1).visible,
            "Explicit count, empty label or description override failed");
    layout = alert.layout(300, 400, 26, 13);
    require(layout && layout->frame.width == 252 && layout->frame.x == 24 &&
            layout->icon.width == 0 && layout->divider.x == 16 && layout->divider.width == 220 &&
            layout->divider.height == 0 && layout->radius == std::min(layout->frame.width, layout->frame.height) / 2,
            "Narrow or icon-free alert geometry failed");
    auto configurable=config;configurable.preferred_width=500;configurable.metrics.action_horizontal_inset=40;configurable.metrics.action_gap=10;
    configurable.action_count=2;configurable.shape=lvui::AlertShape::rounded;
    require(alert.set_configuration(configurable),"Alert rejected supplied layout metrics");
    auto custom=alert.layout(800,600,26,13);
    require(custom&&custom->actions[1].x==40&&custom->actions[1].width==205&&custom->actions[0].x==255,
            "Alert ignored supplied layout metrics");
    require(alert.set_configuration(config),"Alert failed to restore its prior configuration");
    const auto old = alert.configuration();
    config.maximum_width = 0;
    require(!alert.set_configuration(config) && alert.configuration() == old,
            "Invalid width changed the current alert");
    config = old; config.palette.frame.alpha = std::numeric_limits<double>::quiet_NaN();
    require(!alert.set_configuration(config) && !alert.layout(-1, 400, 20, 20) &&
            !alert.layout(400, 400, std::numeric_limits<double>::infinity(), 20),
            "Invalid color or measured extent was accepted");
    config = old; config.action_count = 3; config.action_enabled[1] = false;
    config.secondary_destructive = false;
    require(alert.set_configuration(config) && !alert.action(1).enabled &&
            !alert.action(1).destructive && alert.action(1).tone == lvui::ButtonTone::normal,
            "Explicit secondary policy or disabled action failed");
}
