#pragma once
#include <iiGUI/Image.h>
#include <iiSDKCore/Core/Property/Observable.h>
#include <memory>

// Explicit reactive values and commands for compile-time integration only.
struct NativeColorRangeModel final {
    ii::core::Observable<double> center{0},outer_start{-60},inner_start{-30},inner_end{30},outer_end{60};
    ii::core::Observable<bool> enabled{true};
    ii::core::Observable<std::shared_ptr<const ii::gui::RasterImage>> spectrum{nullptr};
    void center_changed(double value) {center.set(value);}
    void outer_start_changed(double value) {outer_start.set(value);}
    void inner_start_changed(double value) {inner_start.set(value);}
    void inner_end_changed(double value) {inner_end.set(value);}
    void outer_end_changed(double value) {outer_end.set(value);}
};
