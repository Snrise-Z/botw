#pragma once

#include <basis/seadTypes.h>

#include <nn/g3d/g3d_SkeletalAnimObj.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysAnimationAccessKey.h"
#include "gsys/gsysSkeletalAnmType.h"

namespace gsys {

class PartialSkeletalAnmBase;

/// A slot in which a skeletal animation can be played.
class SkeletalAnmSlot {
public:
    enum Flag : u32 {
        ApplyAfterBlend = 1 << 0,
        NeedsBind = 1 << 1,
        Bound = 1 << 2,
    };

    AnimationAccessKey<SkeletalAnmType> mKey;
    const PartialSkeletalAnmBase* mPartial;
    f32 mWeight;
    nn::g3d::SkeletalAnimObj mAnimObj;
    u32 mFlags = 0;
};
KSYS_CHECK_SIZE_NX150(SkeletalAnmSlot, 0xa8);

}  // namespace gsys
