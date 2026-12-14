#include "Game/UI/uiScreenMessageGet.h"

namespace uking::ui {

// NON_MATCHING: the compiler schedules the member initialiser stores in a different order and does
// not merge the zero stores of the pointer members into a single block the way the original does;
// the initialised values and the resulting object are identical.
ScreenMessageGet::ScreenMessageGet() = default;

// NON_MATCHING: the original keeps the address of the first NumberPart in a register while this
// build recomputes it before calling the second NumberPart's destructor; both destroy the parts in
// the same order.
ScreenMessageGet::~ScreenMessageGet() {
    delete mIconHandle;
    if (mCheckAnims) {
        delete[] mCheckAnims;
        mCheckAnims = nullptr;
        mCheckAnimCount = 0;
    }
}

const char* ScreenMessageGet::getLayoutName_() const {
    return "MessageGet_00";
}

ksys::ui::TagProcessor* ScreenMessageGet::doCreateTagProcessor_(sead::Heap* heap) {
    return ksys::ui::ScreenBase::doCreateTagProcessor_(heap);
}

}  // namespace uking::ui
