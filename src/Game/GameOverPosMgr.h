#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

// TODO: incomplete. Only the singleton disposer is implemented so far.
class GameOverPosMgr {
    SEAD_SINGLETON_DISPOSER(GameOverPosMgr)

public:
    GameOverPosMgr() = default;
    virtual ~GameOverPosMgr();

    void init();
    void reset();
    void setGameOverPosition(sead::Vector3f position);

private:
    sead::Vector3f mGameOverPosition;  // 0x28
    s32 _34 = 0;                       // 0x34
    s32 _38 = 0;                       // 0x38
};
KSYS_CHECK_SIZE_NX150(GameOverPosMgr, 0x40);

}  // namespace uking
