#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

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
    f32 _28;                       // 0x28
    f32 _2c;                       // 0x2c
    u32 mIdHash;                   // 0x30
    sead::SafeString mId;          // 0x38
    sead::Vector3f mTranslate;     // 0x48
    s32 mStartHour;                // 0x54
    s32 mEndHour;                  // 0x58
    s32 mDirection;                // 0x5c
    f32 _60;                       // 0x60
    const char* mFalloutFlagName;  // 0x68
    const char* mOpenFlagName;     // 0x70
    const char* mQuestFlagName;    // 0x78
    s32 _80;                       // 0x80
    s32 _84;                       // 0x84
    bool _88;                      // 0x88
    bool _89;                      // 0x89
};
KSYS_CHECK_SIZE_NX150(ShootingStar, 0x90);

/// Calculates a DLC shooting star entry. (0x71010cf868, not decompiled yet.)
void calcShootingStarDLC(ShootingStar* star);

}  // namespace ksys::world
