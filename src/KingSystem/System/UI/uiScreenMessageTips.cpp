#include "KingSystem/System/UI/uiScreenMessageTips.h"

namespace ksys::ui {

// NON_MATCHING: the secondary vtables resolve to different offsets inside the vtable group because
// the base classes do not declare their full virtual function set yet (the same limitation as
// ScreenBaseEx). This also applies to the generated thunks and deleting destructor.
ScreenMessageTips::ScreenMessageTips() {
    _3a8 = 0x1d0000001d;
    _3b0 = 3;
}

ScreenMessageTips::~ScreenMessageTips() = default;

void ScreenMessageTips::doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) {
    eui::Screen::doDraw_(info);
}

}  // namespace ksys::ui
