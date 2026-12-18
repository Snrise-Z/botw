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
    // 0x84
    f32 mCurrentRotSpeed{};
    // 0x88
    f32 mTargetRotSpeed{};
    // 0x8c
    f32 mRotAccel{};
    // 0x90
    ksys::phys::StaticCompoundRigidBodyGroup* mFieldBodyGroup{};
    // 0x98
    s32 mFieldBodyGroupIdx{};
    // 0x9c
    u8 _9c[4]{};
    // 0xa0
    void* _a0{};
    // 0xa8
    void* _a8{};
    // 0xb0
    s32 _b0{};
    // 0xb4
    s16 _b4{};
    // 0xb6
    u8 _b6[2]{};
    // 0xb8
    f32 _b8{};
    // 0xbc
    f32 _bc{};
    // 0xc0
    f32 _c0{};
    // 0xc4
    u8 _c4{};
    // 0xc5
    u8 _c5[3]{};
};

}  // namespace uking::action
