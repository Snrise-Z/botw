#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace xlink2 {
class HandleSLink;
}

namespace ksys::phys {
class StaticCompoundRigidBodyGroup;
}

namespace uking::action {

class DungeonRotateBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DungeonRotateBase, ksys::act::ai::Action)
public:
    explicit DungeonRotateBase(const InitArg& arg);
    ~DungeonRotateBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void applyParams() override;
    void loadParams_() override;

    /// Angular velocity of the current rotation, in radians per frame.
    f32 getCurrentRotateSpeed() const { return mCurrentRotateSpeed; }

protected:
    void calc_() override;

    virtual void initTargetRotateSpeed();
    virtual void initCurrentRotateSpeed();
    virtual void setRotateAccel(f32 speed);
    virtual void updateRotateSpeed();

    /// Rotates the dungeon unit by @a delta and updates the extra transform of the group.
    void applyRotation(const sead::Vector3f& delta, bool reversed);
    /// Called once the rotation has reached its target.
    void onRotateStop();

    // static_param at offset 0x20
    const int* mRotateAxisIndex_s{};
    // map_unit_param at offset 0x28
    const int* mInitDgnPriority_m{};
    // map_unit_param at offset 0x30
    const int* mCameraPattern_m{};
    // map_unit_param at offset 0x38
    const int* mRemainsPartType_m{};
    // map_unit_param at offset 0x40
    const float* mTiltAngularSpeed_m{};
    // map_unit_param at offset 0x48
    const float* mInitDgnRotRad_m{};
    // map_unit_param at offset 0x50
    const float* mCameraPower_m{};
    // map_unit_param at offset 0x58
    const float* mCameraRange_m{};
    // map_unit_param at offset 0x60
    const float* mVelocityControlRate_m{};
    // map_unit_param at offset 0x68
    const float* mAngleVelocityControlAccelDeg_m{};

    sead::Vector3f mRotationAxis = sead::Vector3f::ey;
    s32 mTransformIndex = 0;
    f32 mCurrentRotRad = 0.0f;
    f32 mCurrentRotateSpeed = 0.0f;
    f32 mTargetRotateSpeed = 0.0f;
    f32 mRotateAccel = 0.0f;
    ksys::phys::StaticCompoundRigidBodyGroup* mFieldBodyGroup = nullptr;
    s32 mFieldBodyGroupIdx = -1;
    xlink2::HandleSLink* mRotateHandle = nullptr;
    xlink2::HandleSLink* mFixedProxyRotateHandle = nullptr;
    s32 mRotateSoundFadeDelay = 0;
    bool mClockwise = false;
    bool mSuppressGearSound = false;
    f32 mGearRotationDelta = 1.0f;
    f32 mCameraPowerOverride = 100.0f;
    f32 mCameraRangeOverride = 100.0f;
    bool mOverrideCameraParams = false;

private:
    f32 getControlledRotateSpeed() const;
};
KSYS_CHECK_SIZE_NX150(DungeonRotateBase, 0xc8);

}  // namespace uking::action
