#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysAnimationAccessKey.h"
#include "gsys/gsysG3dResAnimationEx.h"

#include <nn/g3d/g3d_AnimObj.h>

namespace gsys {

/// A slot in which a material animation can be played.
class MaterialAnmSlot {
public:
    /// A slot that is not bound to an animation yet.
    MaterialAnmSlot() {
        mKey.reset();
        mBuffer = nullptr;
        mAnimObj = nullptr;
        mState = 0xffff;
    }

    AnimationAccessKey<MaterialAnmType> mKey;  // 0x00
    u32 _04;                                   // 0x04
    /// Scratch memory the animation object was built in; null for the slots that were not bound.
    void* mBuffer;                 // 0x08
    nn::g3d::AnimObj* mAnimObj;    // 0x10
    u32 mState;                    // 0x18
    sead::PtrArray<void*> mBinds;  // 0x20
};
KSYS_CHECK_SIZE_NX150(MaterialAnmSlot, 0x30);

}  // namespace gsys
