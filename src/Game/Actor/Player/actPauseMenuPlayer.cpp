#include "Game/Actor/Player/actPauseMenuPlayer.h"
#include "Game/OnUiActorMgr.h"

namespace uking::ui {
bool getEquippedArrowName(sead::BufferedSafeString* out);
}

namespace uking::act {

void PauseMenuPlayer::clearItemResistLevels() {
    mHotResistLevel = 0;
    mColdResistLevel = 0;
    mBurnResistLevel = 0;
}

void PauseMenuPlayer::preCalc() {}

void PauseMenuPlayer::setPendingCreatedWeapon(s32 slot) {
    mPendingCreatedWeaponFlags |= static_cast<u8>(1 << slot);
}

bool PauseMenuPlayer::getArrowName(sead::BufferedSafeString* out) const {
    // The preview can change before the request is applied to the equipped item.
    if (OnUiActorMgr::instance() &&
        OnUiActorMgr::instance()->getRequestedEquipItemName().findIndex("Arrow") != -1) {
        out->format("%s", OnUiActorMgr::instance()->getRequestedEquipItemName().cstr());
        return true;
    }

    return ui::getEquippedArrowName(out);
}

}  // namespace uking::act
