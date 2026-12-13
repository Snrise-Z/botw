#include "KingSystem/System/UI/uiScreenHomeNixSign.h"

namespace ksys::ui {

// NON_MATCHING: the constructor installs the secondary vtables at different offsets inside the
// vtable group because the base classes do not declare their full virtual function set yet; the
// stored values are identical.
ScreenHomeNixSign::ScreenHomeNixSign() {
    _2fc = 0;
}

}  // namespace ksys::ui
