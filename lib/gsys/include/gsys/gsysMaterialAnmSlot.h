#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysAnimationAccessKey.h"
#include "gsys/gsysG3dResAnimationEx.h"

#include <nn/g3d/g3d_AnimObj.h>

namespace gsys {

/// A slot in which a material animation can be played.
class MaterialAnmSlot {
public:
    AnimationAccessKey<MaterialAnmType> mKey;  // 0x00
    u8 _04[0xc];                               // 0x04
    nn::g3d::AnimObj* mAnimObj;                // 0x10
    u8 _18[0x18];                              // 0x18
};
KSYS_CHECK_SIZE_NX150(MaterialAnmSlot, 0x30);

}  // namespace gsys
