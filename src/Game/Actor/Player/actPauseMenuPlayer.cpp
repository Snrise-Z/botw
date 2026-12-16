#include "Game/Actor/Player/actPauseMenuPlayer.h"

namespace uking::act {

void PauseMenuPlayer::clearItemResistLevels() {
    mHotResistLevel = 0;
    mColdResistLevel = 0;
    mBurnResistLevel = 0;
}

void PauseMenuPlayer::setPendingCreatedWeapon(s32 slot) {
    mPendingCreatedWeaponFlags |= static_cast<u8>(1 << slot);
}

}  // namespace uking::act
