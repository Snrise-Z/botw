#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace ksys::phys {
class CharacterController;
}  // namespace ksys::phys

namespace uking::action {

class NavMeshMoveBase : public ActionEx {
    SEAD_RTTI_OVERRIDE(NavMeshMoveBase, ActionEx)
public:
    explicit NavMeshMoveBase(const InitArg& arg);
    ~NavMeshMoveBase() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void updateMoveSpeed();
    virtual void updateRotation();
    virtual void playMoveAS() = 0;
    virtual sead::Vector3f* getTargetPos();
    /// Applies @a speed along @a dir to @a cc.
    virtual void applyMoveVelocity(ksys::phys::CharacterController* cc, const sead::Vector3f& dir,
                                   f32 speed);

    virtual void setRotationMtx(const sead::Matrix34f& mtx);

    bool isTargetInAttackRange();
    f32 getSpeed() const;
    f32 getRotSpd() const;

    // static_param at offset 0x20
    const int* mWeaponIdx_s{};
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    const float* mRotSpd_s{};
    // static_param at offset 0x38
    const float* mFinRadius_s{};
    // static_param at offset 0x40
    const float* mFinRotate_s{};
    // static_param at offset 0x48
    const float* mAccRatio_s{};
    // static_param at offset 0x50
    const bool* mIsCheckCliff_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};

    ksys::VFRValue mMoveSpeed{0.0f};
    sead::Matrix33f mRotationMtx;
    ksys::Timer mCliffTimer{0.0f, 0.0f};
    f32 mSavedDesiredSpeed = 0.0f;
    f32 mSavedMaxSpeed = 0.0f;
};
KSYS_CHECK_SIZE_NX150(NavMeshMoveBase, 0xa8);

}  // namespace uking::action
