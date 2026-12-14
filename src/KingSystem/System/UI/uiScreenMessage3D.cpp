#include "KingSystem/System/UI/uiScreenMessage3D.h"

#include <prim/seadDelegate.h>

#include "KingSystem/Utils/seadMessageSetBase.h"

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

// The balloon's tag handler is passed to eui::TextBoxEx::processAppTag as an
// IDelegate1<const sead::MessageSet<char16_t>::TagInfo*>; force the out-of-line copies emitted by
// the original.
namespace sead {
template class Delegate1<ksys::ui::ScreenMessage3D::Balloon, const MessageSet<char16_t>::TagInfo*>;
}  // namespace sead
