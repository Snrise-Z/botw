#include "KingSystem/System/UI/uiScreenMessage3D.h"

namespace ksys::ui {

// NON_MATCHING: the secondary vtables resolve to different offsets inside the vtable group because
// the base classes do not declare their full virtual function set yet (the same limitation as
// ScreenBaseEx). The pool's stores are also scheduled in a different order.
ScreenMessage3D::ScreenMessage3D() {}

// NON_MATCHING: same secondary-vtable offset difference as the constructor. This also applies to
// the generated thunks and deleting destructor.
ScreenMessage3D::~ScreenMessage3D() = default;

void ScreenMessage3D::doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) {
    eui::Screen::doDraw_(info);
}

ScreenMessage3D::Balloon::~Balloon() = default;

}  // namespace ksys::ui
