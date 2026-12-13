#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class NavMeshQueryRequest;
}

namespace uking::act {

/// Work area used while a horse call (summoning) query is in flight.
struct HorseCallState {
    // 0x00
    ksys::phys::NavMeshQueryRequest* query = nullptr;
    // 0x08
    ksys::act::BaseProcLink link;
    // 0x18
    sead::Matrix34f matrix;
    // 0x48
    s32 state = 0;
    // 0x4c
    bool flag = false;
};
KSYS_CHECK_SIZE_NX150(HorseCallState, 0x50);

void initHorseCallStateMaybe(HorseCallState* state);
void destroyHorseCallStateMaybe(HorseCallState* state);

}  // namespace uking::act
