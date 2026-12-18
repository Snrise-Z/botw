#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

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
    // 0x70
    sead::Vector3f mRotationAxis{};
    // 0x7c
    f32 _7c{};
    // 0x80
    f32 mCurrentRotRad{};
    /// Angular velocity of the current rotation, in radians per frame.
    f32 mCurrentRotateSpeed = 0.0f;  // 0x84
    // 0x88
    u8 _88[0x8]{};
    // 0x90
    ksys::phys::StaticCompoundRigidBodyGroup* mFieldBodyGroup{};
    // 0x98
    u8 _98[0x30]{};
};
KSYS_CHECK_SIZE_NX150(DungeonRotateBase, 0xc8);

}  // namespace uking::action
