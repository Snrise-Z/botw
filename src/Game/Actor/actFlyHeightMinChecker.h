#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act::ai {
class ActionBase;
}

namespace uking::act {

/// Keeps the owning action at least a minimum height above the ground.
class FlyHeightMinChecker {
public:
    explicit FlyHeightMinChecker(ksys::act::ai::ActionBase* owner);
    virtual ~FlyHeightMinChecker();

    bool loadParams();
    void reset();
    void leave();

private:
    /* 0x08 */ const f32* mFlyHeightMin_s{};
    /* 0x10 */ ksys::act::ai::ActionBase* mOwner{};
    /* 0x18 */ s32 mFramesUntilGroundCheck{};
    /* 0x1c */ f32 mMinHeight = -100.0f;
};
KSYS_CHECK_SIZE_NX150(FlyHeightMinChecker, 0x20);

}  // namespace uking::act
