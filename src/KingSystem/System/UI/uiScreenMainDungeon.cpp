#include "KingSystem/System/UI/uiScreenMainDungeon.h"

namespace ksys::ui {

// NON_MATCHING: the constructor installs the secondary vtables at different offsets inside the
// vtable group because the base classes do not declare their full virtual function set yet, and it
// schedules the state initialisation at a different point; the stored values are identical.
ScreenMainDungeon::ScreenMainDungeon() {
    _2fc = 3;
    mTitleState = 3;
    mLocationNameState = 3;
    mMessagePageIndex = 0;
}

// NON_MATCHING: the destructor and its compiler-generated non-virtual thunks and deleting
// destructor install the secondary vtables at different offsets inside the vtable group because the
// base classes do not declare their full virtual function set yet.
ScreenMainDungeon::~ScreenMainDungeon() {
#ifdef MATCHING_HACK_NX_CLANG
    asm("");
#endif
}

TagProcessor* ScreenMainDungeon::doCreateTagProcessor_(sead::Heap* heap) {
    return ScreenBase::doCreateTagProcessor_(heap);
}

}  // namespace ksys::ui
