#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

class SoundGroup;

/// Key used to decide whether two sound sources should be unified into the same target.
struct SoundSourceUnifierCondition {
    sead::FixedSafeString<64> mName;  // 0x00
    u32 mArbiterFrame;                // 0x58
    SoundGroup* mSoundGroup;          // 0x60
};
KSYS_CHECK_SIZE_NX150(SoundSourceUnifierCondition, 0x68);

}  // namespace aal
