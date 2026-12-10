#pragma once

namespace lvui {
// Focus-scoped edit commands a collection or table reports to the app when it
// has focus, no text input or native control is active and the widget itself
// does not consume the key. The host normalizes Command (macOS) and Control
// (Windows, Linux): primary+C/X/V, and primary+Backspace (macOS) or Delete.
enum class EditCommand { copy, cut, paste, delete_selection };
} // namespace lvui
