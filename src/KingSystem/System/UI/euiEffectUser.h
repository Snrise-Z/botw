#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Pane;
}

namespace xlink2 {
class UserInstance;
class ToolConnectionContext;
}  // namespace xlink2

namespace eui {

class Animator;
class LayoutEx;

/// Base class of the users that drive an XLink effect instance from UI panes.
///
/// The XLink user instance is created once per screen and the panes marked with the
/// "EffectLinkOn" user data are registered here so that effects can be attached to them.
class EffectUser {
public:
    /// A pane that an effect can be emitted from.
    struct Bone {
        nn::ui2d::Pane* mPane = nullptr;        // 0x00
        LayoutEx* mLayout = nullptr;            // 0x08
        const char* mName = nullptr;            // 0x10
        alignas(16) sead::Matrix44f mWorldMtx;  // 0x20
    };

    /// One action slot of the XLink user instance, backed by a UI animator.
    struct ActionSlot {
        Animator* mAnimator = nullptr;  // 0x00
        const char* mName = nullptr;    // 0x08
        bool mIsActive = false;         // 0x10
    };

    struct BoneList {
        s32 mCount;   // 0x00
        Bone* mData;  // 0x08
    };

    struct ActionSlotList {
        s32 mCount;         // 0x00
        ActionSlot* mData;  // 0x08
    };

    virtual void updateActionsFromAnimators() = 0;

    virtual void calc() const;
    virtual void destroy() const;
    virtual void activate() const;
    virtual void setIsActive(bool is_active) const;

    xlink2::UserInstance* mUserInstance;  // 0x08
    BoneList mBones;                      // 0x10
    ActionSlotList mActionSlots;          // 0x20
    u16 mNumActiveActionSlots;            // 0x30
};

KSYS_CHECK_SIZE_NX150(EffectUser, 0x38);

}  // namespace eui
