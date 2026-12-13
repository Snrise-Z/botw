#include "KingSystem/System/UI/uiScreenFadeDemo.h"

namespace ksys::ui {

// NON_MATCHING: the constructor installs the secondary vtables at different offsets inside the
// vtable group because the base classes do not declare their full virtual function set yet; the
// stored values are identical.
ScreenFadeDemo::ScreenFadeDemo() {}

// NON_MATCHING: the destructor and its compiler-generated non-virtual thunks and deleting
// destructor install the secondary vtables at different offsets inside the vtable group because the
// base classes do not declare their full virtual function set yet.
ScreenFadeDemo::~ScreenFadeDemo() {}

}  // namespace ksys::ui
