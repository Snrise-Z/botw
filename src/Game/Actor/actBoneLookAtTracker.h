#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Runtime state shared by the bone look-at helpers. The helpers below fill it in; the fields the
/// decompiled callers need are named, the rest is still opaque.
struct BoneLookAtTracker {
    // 0x00
    ksys::act::Actor* mOwner;
    // 0x08: sead::SafeString holding the bone name; set up by initBoneLookAtTracker.
    u8 _08[0x10];
    // 0x18
    sead::Vector3f mRotOffsetMin;
    // 0x24
    sead::Vector3f mRotOffsetMax;
    // 0x30
    sead::Vector3f mBaseTargetPos;
    // 0x3c
    u8 _3c[0x4];
    // 0x40: ksys::act::BoneHandle; constructed by initBoneLookAtTracker.
    u8 mBoneHandle[0xa8];
    // 0xe8
    f32 mTraceLRAngleMin;
    // 0xec
    f32 mTraceLRAngleMax;
    // 0xf0
    f32 mTraceDistNear;
    // 0xf4
    f32 mTraceDistFar;
    // 0xf8
    bool mIsActive;
};

void initBoneLookAtTracker(BoneLookAtTracker* tracker, ksys::act::Actor* actor);
void destroyBoneLookAtTracker(BoneLookAtTracker* tracker);
void bindBoneLookAtTracker(BoneLookAtTracker* tracker, const sead::Vector3f* target_pos,
                           const sead::SafeString& bone_name);
void updateBoneLookAtTracker(BoneLookAtTracker* tracker, const sead::Vector3f* target_pos);
void scaleBoneLookAtRotation(BoneLookAtTracker* tracker, f32 scale);
/// Detaches the tracker's bone handle from its actor; called when the action leaves.
void unbindBoneLookAtTracker(BoneLookAtTracker* tracker);

}  // namespace uking::act
