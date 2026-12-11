// Row-set selection modifiers and focus-scoped edit commands of the native table.
#include <LVUI/NativeTable.h>
#include "table_host_test_binding.h"
#include <iiGUI/WidgetState.h>

#include <algorithm>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
void require(bool value, const char* message) { if (!value) throw std::runtime_error(message); }
template<class T> T take(ii::core::Result<T> value) {
    if (!value) { if (value.error().cause) std::rethrow_exception(value.error().cause); throw std::runtime_error(value.error().message); }
    return std::move(*value);
}
template<class T> T take(lvui::TableResult<T> value) {
    if (!value) throw std::runtime_error(value.error().message); return std::move(*value);
}
void good(ii::core::Result<void> value) {
    if (!value) { if (value.error().cause) std::rethrow_exception(value.error().cause); throw std::runtime_error(value.error().message); }
}
}

int main() {
    using namespace ii::gui;
    std::vector<lvui::TableColumn> columns{{.key="name", .title="Name", .width=160}};
    std::vector<lvui::TableRow> rows;
    for (int r = 0; r < 4; ++r) rows.push_back({.key="r" + std::to_string(r), .cells={{.text="row " + std::to_string(r)}}});
    auto source = std::make_shared<lvui::TableMemory>(columns, rows);
    auto controller = std::make_shared<lvui::TableController>(source, lvui::TableSelectionMode::rows);
    lvui::native::TableInput input; input.controller = controller; input.appearance.width = 200; input.appearance.height = 124;
    auto tree = std::make_shared<detail::WidgetState>([](ii::runtime::Task task) { task(); });
    auto host = take(tree->content_host({}, "host", {240, 160}));
    std::optional<lvui::native::NativeTable> table; std::vector<lvui::EditCommand> commands; std::vector<std::string> activated; std::size_t selections = 0;
    good(host.set_content([&](WidgetBuilder& builder) -> ii::core::Result<void> {
        auto view = lvui::native::NativeTable::create(builder, {}, "table", input,
            {.selection_changed = [&](auto) { ++selections; }, .edit_command = [&](lvui::EditCommand command) { commands.push_back(command); },
             .row_activated = [&](std::string row) { activated.push_back(std::move(row)); }});
        if (!view) return std::unexpected(view.error()); table = *view; return {};
    }));
    (void)take(table->frame());
    const auto click = [&](double y, bool primary, bool shift) {
        WidgetInput down{.kind=WidgetInputKind::pointer_down, .x=40, .y=y, .shift=shift, .buttons=1};
#if defined(__APPLE__)
        down.meta = primary;
#else
        down.control = primary;
#endif
        good(tree->input(down)); auto up = down; up.kind = WidgetInputKind::pointer_up; good(tree->input(up));
    };
    click(34, false, false);
    require(take(controller->selected_rows()) == std::vector<std::string>{"r0"} && selections == 1, "A plain click did not select one row");
    click(74, true, false);
    require(take(controller->selected_rows()) == std::vector<std::string>{"r0", "r2"}, "A primary-modifier click did not add a separate row");
    click(34, true, false);
    require(take(controller->selected_rows()) == std::vector<std::string>{"r2"}, "A primary-modifier click did not remove a selected row");
    click(106, false, true);
    require(take(controller->selected_rows()) == std::vector<std::string>{"r0", "r1", "r2", "r3"}, "A shift click did not extend from the anchor");
    good(tree->input({.kind=WidgetInputKind::key_down, .key=WidgetKey::select_all}));
    require(take(controller->selected_rows()).size() == 4 && take(source->snapshot())->revision == 0, "Select all did not select every row");

    WidgetInput copy{.kind=WidgetInputKind::key_down, .key=WidgetKey::copy}; copy.meta = true;
    good(tree->input(copy));
    WidgetInput paste{.kind=WidgetInputKind::text}; paste.content = std::make_shared<const ClipboardContent>();
    good(tree->input(paste));
    WidgetInput remove{.kind=WidgetInputKind::key_down};
#if defined(__APPLE__)
    remove.key = WidgetKey::backspace; remove.meta = true;
#else
    remove.key = WidgetKey::delete_forward;
#endif
    good(tree->input(remove));
    require(commands == std::vector<lvui::EditCommand>{lvui::EditCommand::copy, lvui::EditCommand::paste, lvui::EditCommand::delete_selection},
            "The focused table did not report copy, paste and delete");
    auto typing = copy; typing.text_input_active = true; good(tree->input(typing));
    auto plain_delete = remove; plain_delete.meta = false; plain_delete.control = false;
#if defined(__APPLE__)
    good(tree->input(plain_delete));
#endif
    require(commands.size() == 3, "An edit command fired during text input or without its modifier");

    const auto press = [&](double y, std::uint32_t count, double timestamp, double releaseY) {
        WidgetInput down{.kind=WidgetInputKind::pointer_down, .x=40, .y=y, .timestamp=timestamp, .buttons=1, .native_click_count=count};
        good(tree->input(down)); auto up=down; up.kind=WidgetInputKind::pointer_up; up.y=releaseY; good(tree->input(up));
    };
    press(34,1,1.0,34); press(34,2,1.2,34);
    require(activated==std::vector<std::string>{"r0"}, "A completed double click must activate the selected row once");
    good(tree->input({.kind=WidgetInputKind::key_down, .key=WidgetKey::enter}));
    require(activated==std::vector<std::string>({"r0","r0"}), "Enter must activate the current row");
    press(34,1,2.0,34); press(74,2,2.2,74);
    press(34,1,3.0,34); press(34,2,3.2,74);
    require(activated.size()==2, "Different rows and dragged releases must not activate a row");
    auto textEnter=WidgetInput{.kind=WidgetInputKind::key_down, .key=WidgetKey::enter, .text_input_active=true};
    good(tree->input(textEnter));
    require(activated.size()==2, "Text input must not activate the table row");
    press(34,0,4.0,34); press(34,0,4.2,34);
    require(activated.size()==3 && activated.back()=="r0", "Timed double clicks work when the platform supplies no click count");
    (void)take(tree->drawing_snapshot({240,160}));
    const auto accessible=take(tree->accessibility_snapshots());
    const auto cell=std::ranges::find_if(accessible,[](const auto &node){return node.native_class=="iiGUI.VirtualAccessibility" && node.accessibility_name=="Name, row 1";});
    require(cell!=accessible.end(), "The accessible first row must exist");
    good(tree->input({.kind=WidgetInputKind::activate,.target=cell->id}));
    require(activated.size()==4 && activated.back()=="r0", "Accessible activation must forward the selected row");

    tree->close();
}
