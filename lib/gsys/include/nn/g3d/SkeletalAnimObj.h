#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "nn/g3d/AnimFrameCtrl.h"

namespace sead {
class Heap;
}

namespace nn::g3d {

class ResSkeletalAnim;

/// Partial model of a g3d skeletal animation object. Only the members used by gsys are declared;
/// the AnimObj base data is not modelled yet.
class SkeletalAnimObj {
public:
    struct InitializeArgument {
        u8 _00[0x10];                     // 0x00
        u64 mMemorySize;                  // 0x10
        const ResSkeletalAnim* mResAnim;  // 0x18
    };

    /// Builder configured by the caller before the animation object is initialized.
    struct Builder : InitializeArgument {};

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t bufferSize);

    u8 _00[8];                  // 0x00
    AnimFrameCtrl* mFrameCtrl;  // 0x08
    u8 _10[0x40];               // 0x10
    u8* mBuffer;                // 0x50
    u8 _58[0x30];               // 0x58
    u32 mAnimIndex;             // 0x88
    u8 _8c[0x4];                // 0x8c
};
KSYS_CHECK_SIZE_NX150(SkeletalAnimObj, 0x90);

}  // namespace nn::g3d
