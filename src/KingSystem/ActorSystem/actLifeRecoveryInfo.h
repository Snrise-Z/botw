#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actLifeRecoverParams.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Tracks the extra HP that Master Mode enemies slowly recover.
class LifeRecoverInfo {
public:
    LifeRecoverInfo();

    bool init(const LifeRecoverParams& params);

    // Consumes damage with the extra HP and modifies the damage that goes through.
    bool onApplyDamage(s32& damage);

    // Resets the recovery counter and clears the "recovering" flag.
    void onApplyDamage_0();

    // Clears the extra HP and resets the recovery counter; used when the actor is fully healed.
    void reset();

    void printLifeRecoverInfo(u32 life, const char** output);

    /* 0x00 */ ksys::Timer mCounterTimer;
    /* 0x0c */ ksys::Timer mRecoverTimer;
    /* 0x18 */ s32 mExtraHp;
    /* 0x1c */ s32 mExtraHpMax;
    /* 0x20 */ s32 mMaxLife;
    /* 0x24 */ f32 mRecoverFactor;
    /* 0x28 */ f32 mInitialCounter;
    /* 0x2c */ f32 mCounterReset;
    /* 0x30 */ u8 mFlags;
    /* 0x31 */ u8 _31[3];

    enum FlagBit {
        FlagBit_Enabled = 0,
        FlagBit_Recovering = 1,
        FlagBit_ForceShow = 2,
    };
};
KSYS_CHECK_SIZE_NX150(LifeRecoverInfo, 0x34);

}  // namespace ksys::act
