#include "Game/Actor/Player/actPauseMenuPlayer.h"

namespace uking::act {

void PauseMenuPlayer::clearItemResistLevels() {
    mHotResistLevel = 0;
    mColdResistLevel = 0;
    mBurnResistLevel = 0;
}

}  // namespace uking::act
