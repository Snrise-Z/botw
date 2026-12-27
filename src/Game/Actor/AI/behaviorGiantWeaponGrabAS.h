#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class GiantWeaponGrabAS : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GiantWeaponGrabAS, ksys::act::ai::Behavior)
public:
    explicit GiantWeaponGrabAS(const InitArg& arg);
    ~GiantWeaponGrabAS() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const s32* mTargetBone{};
    /* 0x30 */ const s32* mWeaponIdx{};
    /* 0x38 */ const s32* mLeftTargetBone{};
    /* 0x40 */ const f32* mVeryThinFrame{};
    /* 0x48 */ const f32* mThinFrame{};
    /* 0x50 */ const f32* mNormalFrame{};
    /* 0x58 */ const f32* mThickFrame{};
    /* 0x60 */ sead::SafeString mASName;
    /* 0x70 */ sead::SafeString mPartialBones[3];
    /* 0xa0 */ sead::SafeString mLeftPartialBones[3];
    /// Address of the AI tree variable, not the bone unit itself.
    /* 0xd0 */ void* mGiantPartBoneUnitSlot{};
    /* 0xd8 */ bool mHasWeapon{};
    /* 0xd9 */ bool mUseLeftHand{};
    /// The slot retained after acquiring a reference to its unit during initialization.
    /* 0xe0 */ void* mAcquiredUnitSlot{};
};
KSYS_CHECK_SIZE_NX150(GiantWeaponGrabAS, 0xe8);

}  // namespace uking::behavior
