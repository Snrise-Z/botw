#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Parameters used to initialise a LifeRecoverInfo. Filled in by getLifeRecoverParams.
struct LifeRecoverParams {
    /* 0x00 */ s32 mExtraHpMax;
    /* 0x04 */ s32 mMaxLife;
    /* 0x08 */ f32 mRecoverFactor;
    /* 0x0c */ f32 mInitialCounter;
    /* 0x10 */ f32 mCounterReset;
    /* 0x14 */ u8 mEnabled;
};

/// Tracks the extra HP that Master Mode enemies slowly recover.
class LifeRecoverInfo {
public:
    LifeRecoverInfo();

    bool init(const LifeRecoverParams& params);

    // Consumes damage with the extra HP and modifies the damage that goes through.
    bool onApplyDamage(s32& damage);

    // Resets the recovery counter and clears the "recovering" flag.
    void onApplyDamage_0();

    void printLifeRecoverInfo(u32 life, const char** output);

    /* 0x00 */ f32 mCounter;
    /* 0x04 */ f32 mCounter2;
    /* 0x08 */ f32 _8;
    /* 0x0c */ f32 _c;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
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
