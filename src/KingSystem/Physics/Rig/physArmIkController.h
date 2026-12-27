#pragma once

#include <container/seadSafeArray.h>
#include <gsys/gsysModelAccessKey.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Physics/Rig/physIkControllerBase.h"
#include "KingSystem/Physics/physLayerMaskBuilder.h"

namespace ksys::phys {

class TwoBoneIk;

/// Adjusts both wrists to nearby surfaces using ray and sphere casts.
class ArmIkController : public IkControllerBase {
    SEAD_RTTI_OVERRIDE(ArmIkController, IkControllerBase)

public:
    ~ArmIkController() override;

private:
    ArmIkController();
    void reset() override;
    void calc(const sead::Matrix34f& mtx, bool on_ground, f32 speed,
              SystemGroupHandler* group_handler) override;

    // The factory sets both solvers and calls reset. The destroy routine frees them before delete.
    /* 0x40 */ sead::SafeArray<TwoBoneIk*, 2> mArms;
    /* 0x50 */ sead::BitFlag16 mFlags;
    /* 0x54 */ f32 mWeight = 1.0f;
    /* 0x58 */ f32 mWeightRate = 0.2f;
    /* 0x5c */ sead::SafeArray<f32, 2> mPositionLerpRates;
    /* 0x64 */ sead::SafeArray<f32, 2> mArmWeights;
    /* 0x6c */ sead::SafeArray<sead::Vector3f, 2> mTargetPositions;
    /* 0x84 */ sead::SafeArray<sead::Vector3f, 2> mContactNormals;
    /* 0x9c */ sead::SafeArray<sead::Vector3f, 2> mAnimatedWristPositions;
    /* 0xb8 */ LayerMaskBuilder mLayers;
};
KSYS_CHECK_SIZE_NX150(ArmIkController, 0xd0);

/// Drives the wrists towards supplied world transforms and adjusts the spine above the root.
class ArmSpineIkController : public IkControllerBase {
    SEAD_RTTI_OVERRIDE(ArmSpineIkController, IkControllerBase)

public:
    ~ArmSpineIkController() override;

private:
    ArmSpineIkController();
    void reset() override;
    void calc(const sead::Matrix34f& mtx, bool on_ground, f32 speed,
              SystemGroupHandler* group_handler) override;

    // As for ArmIkController, solver lifetime is managed outside the constructor and destructor.
    /* 0x040 */ sead::SafeArray<TwoBoneIk*, 2> mArms;
    /* 0x050 */ sead::SafeArray<sead::Matrix34f, 2> mWristTargets;
    /* 0x0b0 */ sead::SafeArray<bool, 2> mArmEnabled;
    /* 0x0b4 */ sead::SafeArray<f32, 2> mArmWeights;
    /* 0x0bc */ sead::BitFlag16 mFlags;
    /* 0x0c0 */ f32 mWeight = 1.0f;
    /* 0x0c4 */ f32 mWeightRate = 0.2f;
    /* 0x0c8 */ LayerMaskBuilder mLayers;
    /* 0x0e0 */ gsys::Model* mModel = nullptr;
    /* 0x0e8 */ gsys::BoneAccessKeyEx mRootKey;
    /* 0x120 */ gsys::BoneAccessKeyEx mSpineKey;
    /* 0x158 */ f32 mSpineWeight = 0.0f;
    /* 0x15c */ s32 mRootChainIndex = -1;
    /* 0x160 */ s32 mSpineChainIndex = -1;
    /* 0x164 */ bool mSpineEnabled = false;
    /* 0x168 */ sead::Vector3f mSmoothedMovement = sead::Vector3f::ey;
    /* 0x174 */ f32 mMovementLerpRate = 1.0f;
    /* 0x178 */ sead::Vector3f mPreviousPosition = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(ArmSpineIkController, 0x188);

}  // namespace ksys::phys
