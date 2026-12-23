#include <LVUI/NativeDropdownButton.h>
#include <iiGUI/NativeDropdownButtonView.h>
#include <iiGUI/SvgImageCache.h>
#include <iiGUI/WidgetState.h>
#include <algorithm>
#include <cmath>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>
namespace lvui::native {
using ButtonModel=ii::gui::BasicButton<ButtonHostModelPolicy>;
using DropdownInput=DropdownInputValue<ii::gui::RasterImage>;
using DropdownButtonModel=ii::gui::BasicDropdownButton<DropdownModelPolicy<ButtonModel>>;
using NativeDropdownButton=DropdownBinding<ii::gui::BasicButton,ii::gui::BasicDropdownButton,ii::gui::BasicNativeDropdownButton,ii::gui::CachedSvgDecoder,ii::gui::Widget>;
}
namespace {
void require(bool value,const char* message){if(!value)throw std::runtime_error(message);}
template<class T>T take(ii::core::Result<T> value){if(!value)throw std::runtime_error(value.error().message);return std::move(*value);}
void good(ii::core::Result<void> value){if(!value){if(value.error().cause)std::rethrow_exception(value.error().cause);throw std::runtime_error(value.error().message);}}
struct IconSource final:lvui::IconSource {
    mutable unsigned calls=0;
    std::uint64_t revision()const noexcept override{return 1;}
    lvui::IconResult<std::shared_ptr<const lvui::IconAsset>> resolve(std::string_view)const override{
        ++calls;return std::make_shared<const lvui::IconAsset>(lvui::IconAsset{
            "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"2\" height=\"2\"><rect width=\"2\" height=\"2\"/></svg>"});
    }
};
bool has_text(const ii::gui::CanvasFrame& frame,std::string_view text){
    for(const auto& run:frame.texts)if(run.text==text)return true;
    for(const auto& layer:frame.overlays)for(const auto& run:layer.texts)if(run.text==text)return true;
    return false;
}
bool has_fill(const ii::gui::CanvasFrame& frame,const ii::gui::Rect& bounds){
    for(const auto& panel:frame.panels)if(panel.bounds==bounds&&panel.stroke_width==0)return true;
    for(const auto& layer:frame.overlays)for(const auto& panel:layer.panels)if(panel.bounds==bounds&&panel.stroke_width==0)return true;
    return false;
}
bool has_image(const ii::gui::CanvasFrame& frame,const std::shared_ptr<const ii::gui::RasterImage>& image){
    for(const auto& run:frame.images)if(run.image==image)return true;
    for(const auto& layer:frame.overlays)for(const auto& run:layer.images)if(run.image==image)return true;
    return false;
}
bool has_image_at(const ii::gui::CanvasFrame& frame,const std::shared_ptr<const ii::gui::RasterImage>& image,
                  const ii::gui::Rect& bounds,const std::optional<ii::gui::Color>& tint={}){
    const auto matches=[&](const auto& images){return std::ranges::any_of(images,[&](const auto& run){
        return run.image==image&&run.bounds==bounds&&run.tint==tint;
    });};
    if(matches(frame.images))return true;
    return std::ranges::any_of(frame.overlays,[&](const auto& layer){return matches(layer.images);});
}
bool has_focus_outline(const ii::gui::CanvasFrame& frame,const ii::gui::Rect& bounds){
    const auto matches=[&](const auto& panels){return std::ranges::any_of(panels,[&](const auto& panel){
        return panel.stroke_width==1.5f&&panel.bounds.x==bounds.x-3&&panel.bounds.y==bounds.y-3&&
            panel.bounds.width==bounds.width+6&&panel.bounds.height==bounds.height+6&&panel.radius==11;
    });};
    if(matches(frame.panels))return true;
    return std::ranges::any_of(frame.overlays,[&](const auto& layer){return matches(layer.panels);});
}
ii::gui::Color linear(lvui::StyleColor value){
    const auto channel=[](double x){return float(x<=.04045?x/12.92:std::pow((x+.055)/1.055,2.4));};
    return {channel(value.red),channel(value.green),channel(value.blue),float(value.alpha)};
}
}
int main(){
    using namespace ii::gui;
    auto tree=std::make_shared<detail::WidgetState>([](ii::runtime::Task task){task();});
    auto host=take(tree->content_host({},"host",{350,150}));std::optional<lvui::native::NativeDropdownButton> dropdown,icon;
    lvui::native::DropdownInput value;value.configuration.text="Open";
    std::vector<std::string> events;bool reenter=false;
    lvui::native::NativeDropdownCallbacks callbacks{.clicked=[&]{events.push_back("click");},.pressed=[&]{events.push_back("press");},
        .released=[&]{events.push_back("release");},.canceled=[&]{events.push_back("cancel");
            if(reenter){reenter=false;auto newer=value;newer.configuration.text="Reentered";good(dropdown->set_options(newer));}}};
    good(host.set_content([&](auto& builder)->ii::core::Result<void>{
        auto root=builder.vstack({},"layout",{.spacing=0,.alignment=StackAlignment::leading});if(!root)return std::unexpected(root.error());
        auto first=lvui::native::NativeDropdownButton::create(builder,*root,"dropdown",value,callbacks);if(!first)return std::unexpected(first.error());dropdown=*first;
        lvui::native::DropdownInput icon_value;icon_value.configuration.icon_mode=true;icon_value.configuration.left_padding=4;icon_value.configuration.spacing=-2;
        auto second=lvui::native::NativeDropdownButton::create(builder,*root,"icon",icon_value);if(!second)return std::unexpected(second.error());icon=*second;return {};
    }));
    auto frame=take(tree->drawing_snapshot({350,150}));auto snap=take(dropdown->root().snapshot());auto b=snap.bounds;
    lvui::native::NativeIconCache<ii::gui::CachedSvgDecoder> assets;
    auto indicator=take(assets.resolve("generalchevronDown",{},18));
    auto folder=take(assets.resolve("projectStructure",{},18));
    const auto icon_bounds=take(icon->root().snapshot()).bounds;
    require(snap.accessibility_name=="Open"&&has_text(frame,"Open")&&!has_text(frame,"⌄")&&icon_bounds.width==40&&
        has_image_at(frame,indicator,{b.x+b.width-20,b.y+2,18,18})&&
        has_image_at(frame,folder,{icon_bounds.x+4,icon_bounds.y+2,18,18}),
        "Dropdown did not paint the Figma disclosure and default icon assets");
    auto borderless=value;borderless.configuration.tone=lvui::ButtonTone::borderless;
    good(dropdown->set_options(borderless));frame=take(tree->drawing_snapshot({350,150}));
    require(has_image_at(frame,indicator,{b.x+b.width-20,b.y+2,18,18},linear(value.configuration.palette.primary_hover)),
        "Borderless dropdown disclosure lost its Figma accent color");
    auto accent=value;accent.configuration.tone=lvui::ButtonTone::primary;
    good(dropdown->set_options(accent));frame=take(tree->drawing_snapshot({350,150}));
    require(has_image_at(frame,indicator,{b.x+b.width-20,b.y+2,18,18},linear(value.configuration.palette.text)),
        "Accent dropdown disclosure lost its Figma content color");
    good(dropdown->set_options(value));
    good(tree->input({.kind=WidgetInputKind::pointer_down,.x=b.x+5,.y=b.y+5}));
    good(tree->input({.kind=WidgetInputKind::pointer_up,.x=b.x+5,.y=b.y+5}));
    require(events==std::vector<std::string>({"press","release","click"}),"Dropdown pointer callback order changed");
    events.clear();good(dropdown->root().focus());good(tree->input({.kind=WidgetInputKind::key_down,.key=WidgetKey::enter}));
    good(tree->input({.kind=WidgetInputKind::key_up,.key=WidgetKey::enter}));
    require(events==std::vector<std::string>({"press","release","click"}),"Dropdown keyboard activation failed");
    frame=take(tree->drawing_snapshot({350,150}));
    require(has_focus_outline(frame,b),"Dropdown focus outline does not surround the Figma surface");
    events.clear();good(tree->input({.kind=WidgetInputKind::pointer_down,.x=b.x+5,.y=b.y+5}));
    auto disabling=value;disabling.configuration.enabled=false;reenter=true;good(dropdown->set_options(disabling));
    require(!reenter&&take(dropdown->options()).configuration.text=="Reentered"&&take(dropdown->options()).configuration.enabled&&
        std::ranges::find(events,"cancel")!=events.end(),"Dropdown cancellation overwrote a reentrant update");
    good(dropdown->set_options(value));
    auto image=take(rgba_image(1,1,std::vector<std::uint8_t>{255,255,255,255}));auto updated=take(icon->options());updated.icon=image;good(icon->set_options(updated));
    require(has_image(take(tree->drawing_snapshot({350,150})),image),"Application icon was not drawn");
    auto source=std::make_shared<IconSource>();updated.icon.reset();updated.icon_name="dynamic";updated.icon_source=source;
    good(icon->set_options(updated));const auto lookups=source->calls;++updated.icon_revision;good(icon->set_options(updated));
    require(source->calls==lookups+1,"Explicit dropdown icon revision did not refresh the LVUI source");
    good(tree->input({.kind=WidgetInputKind::pointer_leave}));
    auto port=dropdown->weak_borderless_tone_port();good(port.apply(true));frame=take(tree->drawing_snapshot({350,150}));
    require(!has_fill(frame,b),"Dropdown did not adopt the temporary parent tone");
    value.configuration.tone=lvui::ButtonTone::destructive;value.configuration.width=120;good(dropdown->set_options(value));
    frame=take(tree->drawing_snapshot({350,150}));b=take(dropdown->root().snapshot()).bounds;
    require(b.width==120&&!has_fill(frame,b),"Reactive Dropdown options removed the temporary tone");
    good(port.apply(false));require(has_fill(take(tree->drawing_snapshot({350,150})),b),"Dropdown did not restore its authored tone");
    auto invalid=value;invalid.configuration.height=0;require(!dropdown->set_options(invalid)&&take(dropdown->options()).configuration.width==120,
        "Invalid Dropdown options replaced the live state");
    value.configuration.enabled=false;good(dropdown->set_options(value));events.clear();good(dropdown->root().activate());require(events.empty(),"Disabled Dropdown accepted activation");
    bool rejected=false;std::thread worker([&]{auto r=dropdown->set_options(value);rejected=!r&&r.error().code==ii::core::ErrorCode::wrong_executor;});worker.join();
    require(rejected,"Foreign thread changed Dropdown");good(host.clear_content());require(!port.apply(false)&&port.retired(),"Dropdown tone port retained a retired control");tree->close();
}
