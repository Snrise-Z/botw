#pragma once

#include <basis/seadTypes.h>

#include <nn/g3d/g3d_SkeletalAnimObj.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysAnimationAccessKey.h"
#include "gsys/gsysSkeletalAnmType.h"

namespace gsys {

class ModelResource;

/// A slot in which a skeletal animation can be played.
class SkeletalAnmSlot {
public:
    AnimationAccessKey<SkeletalAnmType> mKey;  // 0x00
    ModelResource* mResource;                  // 0x08
    u8 _10[0x8];                               // 0x10
    nn::g3d::SkeletalAnimObj mAnimObj;         // 0x18
    u8 _a0[0x8];                               // 0xa0
};
KSYS_CHECK_SIZE_NX150(SkeletalAnmSlot, 0xa8);

}  // namespace gsys
