#include "KingSystem/System/UI/uiScreenLoadSaveIcon.h"

namespace ksys::ui {

// NON_MATCHING: the constructor installs the secondary vtables at different offsets inside the
// vtable group because the base classes do not declare their full virtual function set yet; the
// stored values are identical.
ScreenLoadSaveIcon::ScreenLoadSaveIcon() {}

}  // namespace ksys::ui
