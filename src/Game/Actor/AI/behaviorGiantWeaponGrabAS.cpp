#include "Game/Actor/AI/behaviorGiantWeaponGrabAS.h"

namespace uking::behavior {

GiantWeaponGrabAS::GiantWeaponGrabAS(const InitArg& arg) : Behavior(arg) {}

void GiantWeaponGrabAS::enter() {
    mHasWeapon = false;
    mUseLeftHand = false;
}

void GiantWeaponGrabAS::loadParams() {
    getS32(&mTargetBone, "TargetBone");
    getS32(&mWeaponIdx, "WeaponIdx");
    getS32(&mLeftTargetBone, "LeftTargetBone");
    getF32(&mVeryThinFrame, "VeryThinFrame");
    getF32(&mThinFrame, "ThinFrame");
    getF32(&mNormalFrame, "NormalFrame");
    getF32(&mThickFrame, "ThickFrame");
    getString(&mASName, "ASName");
    getString(&mPartialBones[0], "PartialBone0");
    getString(&mPartialBones[1], "PartialBone1");
    getString(&mPartialBones[2], "PartialBone2");
    getString(&mLeftPartialBones[0], "LeftPartialBone0");
    getString(&mLeftPartialBones[1], "LeftPartialBone1");
    getString(&mLeftPartialBones[2], "LeftPartialBone2");
    getAITreeVariable(&mGiantPartBoneUnitSlot, "GiantPartBoneUnit");
}

}  // namespace uking::behavior
