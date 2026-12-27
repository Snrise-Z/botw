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
    enum Flag : u16 {
        NeedsBind = 1 << 0,
        MultipleBindings = 1 << 1,
    };

    /// A slot that is not bound to an animation yet.
    MaterialAnmSlot() { mKey.reset(); }

    bool isBound() const { return int(mKey.getType()) != -1 && mKey.getIndex() != -1; }

    AnimationAccessKey<MaterialAnmType> mKey;  // 0x00
    u32 _04;                                   // 0x04
    /// Scratch memory the animation object was built in; null for the slots that were not bound.
    void* mBuffer = nullptr;
    nn::g3d::AnimObj* mAnimObj = nullptr;
    s16 mModelUnitIndex = -1;
    u16 mFlags = 0;
    /// Includes this slot and the extra slots bound to the same animation on other units.
    sead::PtrArray<MaterialAnmSlot> mBinds;
};
KSYS_CHECK_SIZE_NX150(MaterialAnmSlot, 0x30);

}  // namespace gsys
