#pragma once

#include <basis/seadTypes.h>

#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProc;
}

namespace uking::act {

class RegisteredEnemy;

/// The list of enemies that are registered for the battle state, protected by a spin lock.
/// FIXME: incomplete. Only the fields used by damage/battle code have been modelled.
struct RegisteredEnemyList {
    /* 0x00 */ s32 mSize;
    /* 0x08 */ RegisteredEnemy* mBuffer;
    /* 0x10 */ s32 mCapacity;
    /* 0x14 */ bool mAnyEnemyRegistered;
    /* 0x18 */ SpinLock mLock;
};
KSYS_CHECK_SIZE_NX150(RegisteredEnemyList, 0x20);

/// Counts the registered enemies near the player whose flag 2 bit 25 is set.
s32 countRegisteredEnemiesWithFlags2Bit25NearPlayer(const RegisteredEnemyList* list, f32 distance);

/// Records @a state as the state of the enemy @a enemy in the registered enemy list.
void setRegisteredEnemyState(RegisteredEnemyList* list, ksys::act::BaseProc* enemy, s32 state);

}  // namespace uking::act
