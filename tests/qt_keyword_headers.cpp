// Verify supported umbrella include order and preserve caller macros.
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#define small char
#endif
#define slots
#define signals public
#define emit
#include <LVUI>
#if !defined(slots) || !defined(signals) || !defined(emit) || !defined(small)
#error "LVUI must restore the consuming application's Qt and RPC macros"
#endif
#undef small
static_assert(lvui::ColorPickerButtonSize::small != lvui::ColorPickerButtonSize::large);
int main() { return 0; }
