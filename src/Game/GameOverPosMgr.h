#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

class GameOverPosMgr {
    SEAD_SINGLETON_DISPOSER(GameOverPosMgr)

public:
    GameOverPosMgr() = default;
    virtual ~GameOverPosMgr();

    void init();
    void reset();
    void setGameOverPosition(sead::Vector3f position);

    s32 getGameOverPosCount() const { return mGameOverPosCount; }
    const sead::Vector3f& getGameOverPosition() const { return mGameOverPosition; }

private:
    sead::Vector3f mGameOverPosition;  // 0x28

    /// Number of times setGameOverPosition has been called since the last reset. Starts at -1
    /// and is clamped to 0, so it only ever holds -1 or 0.
    s32 mGameOverPosSetCount = -1;  // 0x34

    /// Incremented (up to 1) the first time a game over position is set after a reset; compared
    /// against MapMarkerDeathPlace's marker index to decide whether its marker is up to date.
    s32 mGameOverPosCount = 0;  // 0x38
};
KSYS_CHECK_SIZE_NX150(GameOverPosMgr, 0x40);

}  // namespace uking
