#include "KingSystem/System/UI/UI.h"

#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/System/UI/uiScreenMessageDialog.h"

namespace ksys::ui {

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

}  // namespace ksys::ui
