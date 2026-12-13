#include "KingSystem/System/UI/uiScreenMessageTips.h"

namespace ksys::ui {

// NON_MATCHING: the secondary vtables resolve to different offsets inside the vtable group because
// the base classes do not declare their full virtual function set yet (the same limitation as
// ScreenBaseEx). This also applies to the generated thunks and deleting destructor. The guide flag
// initialisation is also emitted as a 32-bit store into the field instead of a wider store.
ScreenMessageTips::ScreenMessageTips() {
    mGuideType = cNoGuideType;
    mDisplayedGuideType = cNoGuideType;
    mGuideFlags = 3;
}

ScreenMessageTips::~ScreenMessageTips() = default;

void ScreenMessageTips::doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) {
    eui::Screen::doDraw_(info);
}

}  // namespace ksys::ui
