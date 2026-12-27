#pragma once

#include <math/seadMatrix.h>

#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class LinearFlyAttackBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LinearFlyAttackBase, ksys::act::ai::Action)
public:
    explicit LinearFlyAttackBase(const InitArg& arg);
    ~LinearFlyAttackBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual u32 getAttackType();
    virtual void getTargetUpDir(sead::Vector3f* out) const;
    virtual f32 getUpRotateSpeed() const;

    // static_param at offset 0x20
    const int* mTime_s{};
    // static_param at offset 0x28
    const float* mAttackSpeed_s{};
    // static_param at offset 0x30
    const float* mAttackSlowDownRatio_s{};
    // static_param at offset 0x38
    const float* mTargetHeightOffset_s{};
    // static_param at offset 0x40
    const float* mThroughDist_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};

    /* 0x50 */ act::IgnoreSmallHitDamageCallback mDamageCallback;
    /* 0x78 */ sead::Matrix33f mRotation;
    /* 0x9c */ ksys::Timer mAttackTimer{};
    /* 0xa8 */ sead::Vector3f mStartPos;
    /* 0xb4 */ f32 mAttackDistance{};
    /* 0xb8 */ sead::Vector3f mAttackDir;
    /* 0xc4 */ ksys::VFRValue mSpeed;
    /* 0xd0 */ bool mWasElementEnabled{};
};
KSYS_CHECK_SIZE_NX150(LinearFlyAttackBase, 0xd8);

}  // namespace uking::action
