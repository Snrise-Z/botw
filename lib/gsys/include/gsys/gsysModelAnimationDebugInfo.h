#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "nn/g3d/SkeletalAnimObj.h"

namespace sead {
class Heap;
}

namespace gsys {

class ModelAnimationDebugInfo {
public:
    ~ModelAnimationDebugInfo();

    void initialize(const nn::g3d::SkeletalAnimObj::InitializeArgument& arg, sead::Heap* heap);

private:
    /// Per-skeleton state that is reset before the debug animation objects are set up.
    struct AnimState {
        s16 mCurrentAnim;  // 0x00
        s16 mPrevAnim;     // 0x02
        u8 _04[0x4];       // 0x04
        u32 mFlags;        // 0x08
    };
    KSYS_CHECK_SIZE_NX150(AnimState, 0xc);

    u8 _00[0x10];                    // 0x00
    AnimState mState0;               // 0x10
    nn::g3d::SkeletalAnimObj mObj0;  // 0x20
    AnimState mState1;               // 0xb0
    nn::g3d::SkeletalAnimObj mObj1;  // 0xc0
};
KSYS_CHECK_SIZE_NX150(ModelAnimationDebugInfo, 0x150);

}  // namespace gsys
