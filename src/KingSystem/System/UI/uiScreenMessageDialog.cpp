#include "KingSystem/System/UI/uiScreenMessageDialog.h"

namespace ksys::ui {

// NON_MATCHING: the secondary vtables resolve to different offsets inside the vtable group because
// the base classes do not declare their full virtual function set yet (the same limitation as
// ScreenBaseEx). The constructor also allocates registers and orders the member stores differently.
ScreenMessageDialog::ScreenMessageDialog(bool isTrade) : mIsTrade(isTrade) {}

// NON_MATCHING: same secondary-vtable offset difference as the constructor. This also applies to
// the generated thunks and deleting destructor.
ScreenMessageDialog::~ScreenMessageDialog() = default;

void ScreenMessageDialog::doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) {
    eui::Screen::doDraw_(info);
}

TagProcessor* ScreenMessageDialog::doCreateTagProcessor_(sead::Heap* heap) {
    return ScreenBase::doCreateTagProcessor_(heap);
}

}  // namespace ksys::ui
