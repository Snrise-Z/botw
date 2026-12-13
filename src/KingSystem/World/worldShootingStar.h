#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class InstParamPack;
}

namespace ksys::world {

/// An entry of the DLC "collaboration" shooting star list stored inside the map's static mubin.
class ShootingStar {
public:
    ShootingStar() = default;
    virtual ~ShootingStar() = default;

    /// Tries to spawn the FldObj_DLC_ShootingStarCollaboration actor for this entry.
    /// (0x71010d00b0, not decompiled yet.)
    void spawn();

    // 0x00: vtable
    char mIdBuffer[0x20];          // 0x08
    f32 mFallTimer;                // 0x28
    f32 mCooldownTimer;            // 0x2c
    u32 mIdHash;                   // 0x30
    sead::SafeString mId;          // 0x38
    sead::Vector3f mTranslate;     // 0x48
    s32 mStartHour;                // 0x54
    s32 mEndHour;                  // 0x58
    s32 mDirection;                // 0x5c
    f32 mFallDelay;                // 0x60
    const char* mFalloutFlagName;  // 0x68
    const char* mOpenFlagName;     // 0x70
    const char* mQuestFlagName;    // 0x78
    s32 mFailedRaycastCount;       // 0x80
    s32 mCalcCount;                // 0x84
    bool mIsQuestFlagSet;          // 0x88
    bool mHasSpawnedActor;         // 0x89
};
KSYS_CHECK_SIZE_NX150(ShootingStar, 0x90);

/// Calculates a DLC shooting star entry.
void calcShootingStarDLC(ShootingStar* star);

/// Whether the star is allowed to start falling. (0x71010d0b64, not decompiled yet.)
bool checkCanFall(ShootingStar* star);

/// Whether the actor for a star that has already fallen should be created.
/// (0x71010d0d78, not decompiled yet.)
bool checkCanAppear(ShootingStar* star);

/// Fills the instanced actor parameters for the collaboration shooting star actor.
/// (0x71010d0814, not decompiled yet.)
void setupInstParamPack(ShootingStar* star, act::InstParamPack* pack, sead::Vector3f* pos);

}  // namespace ksys::world
