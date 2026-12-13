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

private:
    /* 0x08 */ const f32* mFlyHeightMin_s{};
    /* 0x10 */ ksys::act::ai::ActionBase* mOwner{};
    /* 0x18 */ u8 _18[0x8];
};
KSYS_CHECK_SIZE_NX150(FlyHeightMinChecker, 0x20);

}  // namespace uking::act
