#include <LVUI/Compiler.h>
#include <stdexcept>
#include <string>

int main() {
    auto code=lvui::compile_native(
        "import vm Model\nWindow { ColorRangeSlider(id: \"range\", center: vm.center, outerStart: vm.outerStart, "
        "innerStart: vm.innerStart, innerEnd: vm.innerEnd, outerEnd: vm.outerEnd, source: vm.spectrum, "
        "width: 320, height: 22, enabled: vm.enabled, onCenterChanged: vm.centerChanged, "
        "onOuterStartChanged: vm.outerStartChanged, onInnerStartChanged: vm.innerStartChanged, "
        "onInnerEndChanged: vm.innerEndChanged, onOuterEndChanged: vm.outerEndChanged) }");
    if (!code) throw std::runtime_error(code.error().message);
    for (const auto* token:{"#include <iiGUI/NativeColorRangeView.h>","ii::gui::NativeColorRange::create",
         "value.center =", "value.outer_start =", "value.inner_start =", "value.inner_end =", "value.outer_end =",
         "value.spectrum =", "center_changed =", "outer_start_changed =", "inner_start_changed =",
         "inner_end_changed =", "outer_end_changed =", "component.set_options(value)"})
        if (code->find(token)==std::string::npos) throw std::runtime_error(std::string("Color range codegen lost ")+token);
    auto plain=lvui::compile_native("Window { ColorRangeSlider() }");
    if (!plain || plain->find("ii::gui::NativeColorRange::create")==std::string::npos)
        throw std::runtime_error("Static color range was not generated");
    lvui::NativeCompileOptions themed;
    themed.style_tokens.overrides["--lvui-theme-metrics-space-8"]=9.0;
    themed.style_tokens.overrides["--lvui-theme-metrics-size-2"]=3.0;
    auto themed_code=lvui::compile_native("Window { ColorRangeSlider() }",themed);
    if (!themed_code) throw std::runtime_error(themed_code.error().message);
    for (const auto* metric:{"value.inset = 9;", "value.track_height = 9;",
                             "value.marker_width = 3;", "value.inner_height = 16;"})
        if (themed_code->find(metric)==std::string::npos)
            throw std::runtime_error(std::string("Color range ignored an LVUI metric: ")+metric);
    themed.style_tokens.overrides["--lvui-theme-metrics-size-2"]=8.0;
    if (lvui::compile_native("Window { ColorRangeSlider() }",themed))
        throw std::runtime_error("Inconsistent color range metrics were accepted");
    for (auto input:{"Window { ColorRangeSlider(outerStart: 40, innerStart: 30) }",
                     "Window { ColorRangeSlider(innerEnd: 60, outerEnd: 20) }",
                     "Window { ColorRangeSlider(center: 360) }",
                     "Window { ColorRangeSlider(width: 8) }",
                     "Window { ColorRangeSlider(source: \"asset.png\") }",
                     "Window { ColorRangeSlider { Label(text: \"child\") } }"})
        if (lvui::compile_native(input)) throw std::runtime_error(std::string("Invalid color range accepted: ")+input);
}
