#include "NativeColorRange.generated.h"

// This verifies the generated declarations against the real iiGUI API without
// opening a native window or invoking an operating-system event loop.
using NativeColorRangeCompiledView=lvui_generated::NativeColorRange;
static_assert(sizeof(NativeColorRangeCompiledView)>0);
int main() {return 0;}
