#include "KingSystem/System/UI/UI.h"

#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/System/UI/uiScreenMessageDialog.h"

namespace ksys::ui {

extern const char* const sScreenNames[99];

UI::UI() = default;

UI::~UI() {
    // Destroy the only non-trivial member explicitly. Clang drops the complete object destructor's
    // vtable pointer store when the member destruction is implicit; keeping the call preserves it.
    mMessage.~FixedSafeString<64>();
}

SEAD_SINGLETON_DISPOSER_IMPL(UI)

// NON_MATCHING: only instruction scheduling differs. The compiler hoists the TriggerParam
// buffer load above the construction of the SafeString temporary and merges its two stores
// into a single pair store.
void UI::init() {
    auto* mgr = gdt::Manager::instance();
    auto& param = mgr->getParam();
    param.get().getBuffer()->getBool2(&mBalloonTextOnOff, "BalloonTextOnOff",
                                      param.shouldCheckPermissions(), true);
}

void UI::setPlacedItemStockNum(bool placed, s32 num) {
    mIsPlacedItemStock = placed;
    if (placed && num < 1)
        num = 1;
    mPlacedItemStockNum = num;

    auto* screen = getSomeMessageSpStuff();
    if (screen)
        screen->setPlacedItemStockNum(placed, num);
}

s32 UI::getTradeItemNum() {
    auto* screen = getSomeMessageSpStuff();
    if (screen)
        return screen->getTradeItemNum();
    return mTradeItemNum;
}

// NON_MATCHING: The compiler loads the external screen name table through the GOT instead of
// addressing it directly. The name comparison and first-match search are identical.
s32 getScreenIdxByName(const char* name) {
    for (s32 i = 0; i < 99; ++i) {
        if (sead::SafeString(sScreenNames[i]) == name)
            return i;
    }
    return 99;
}

}  // namespace ksys::ui
