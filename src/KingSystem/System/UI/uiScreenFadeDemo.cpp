#include "KingSystem/System/UI/uiScreenFadeDemo.h"

namespace ksys::ui {

// NON_MATCHING: the constructor, destructor and their thunks install the secondary vtables at
// different offsets inside the vtable group because the base classes do not declare their full
// virtual function set yet; the same subobject vtables are stored.
ScreenFadeDemo::ScreenFadeDemo() {}

ScreenFadeDemo::~ScreenFadeDemo() {}

}  // namespace ksys::ui
