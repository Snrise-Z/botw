#pragma once

#include <container/seadSafeArray.h>
#include <gsys/gsysModelAccessKey.h>
#include "Game/Actor/actGuardianPart.h"

namespace ksys::phys {
class CapsuleRigidBody;
class Constraint;
}  // namespace ksys::phys

namespace uking::act {

class GuardianBrokenLegPart : public GuardianPart {
    SEAD_RTTI_OVERRIDE(GuardianBrokenLegPart, GuardianPart)

public:
    bool init(sead::Heap* heap, GuardianComponent::PrepareArg& arg) override;
    void finalize(const GuardianComponent::PreDeleteArg& arg) override;
    void setParent(Guardian* parent, s32 index) override;
    void placeAtParent() override;
    void setPartsDropFlag() override;
    void syncWithParent() override;
    void updateBones() override;
    void updateMtxFromBody() override;
    void debugDraw() override;

private:
    /* 0x10 */ sead::SafeArray<gsys::BoneAccessKey, 4> mArmBones;
    /* 0x20 */ ksys::phys::CapsuleRigidBody* mFemur{};
    /* 0x28 */ ksys::phys::CapsuleRigidBody* mTibia{};
    /* 0x30 */ ksys::phys::Constraint* mParentConstraint{};
    /* 0x38 */ ksys::phys::Constraint* mKneeConstraint{};
    /* 0x40 */ s32 mLegIndex = -1;
};
KSYS_CHECK_SIZE_NX150(GuardianBrokenLegPart, 0x48);

}  // namespace uking::act
