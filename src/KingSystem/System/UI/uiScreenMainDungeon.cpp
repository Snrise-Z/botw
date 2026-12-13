#include "KingSystem/System/UI/uiScreenMainDungeon.h"

namespace ksys::ui {

ScreenMainDungeon::ScreenMainDungeon() {
    _2fc = 3;
    mState1 = 3;
    mState2 = 3;
    _308 = 0;
}

ScreenMainDungeon::~ScreenMainDungeon() {
#ifdef MATCHING_HACK_NX_CLANG
    asm("");
#endif
}

TagProcessor* ScreenMainDungeon::doCreateTagProcessor_(sead::Heap* heap) {
    return ScreenBase::doCreateTagProcessor_(heap);
}

}  // namespace ksys::ui
