#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class BackWalkBase : public ActionEx {
    SEAD_RTTI_OVERRIDE(BackWalkBase, ActionEx)
public:
    explicit BackWalkBase(const InitArg& arg);
    ~BackWalkBase() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void updateMoveWhileTurning(ksys::phys::CharacterController* cc) = 0;
    virtual void updateMove(ksys::phys::CharacterController* cc) = 0;

    // static_param at offset 0x20
    const float* mSpeed_s{};
    // static_param at offset 0x28
    const float* mRotSpd_s{};
    // static_param at offset 0x30
    const float* mRotAddRatio_s{};
    // static_param at offset 0x38
    const int* mTime_s{};
    // static_param at offset 0x40
    const float* mFinishDist_s{};
    // static_param at offset 0x48
    const int* mWeaponIdx_s{};
    // static_param at offset 0x50
    const float* mDecelRatio_s{};
    // static_param at offset 0x58
    const bool* mIsCliffCheck_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};

    /* 0x68 */ ksys::VFRValue mRotationSpeed;
    /* 0x74 */ sead::Matrix33f mRotationMtx;
    /* 0x98 */ ksys::Timer mWalkTimer{0.0f, 0.0f};
    /* 0xa4 */ ksys::Timer mBlockedTimer{0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(BackWalkBase, 0xb0);

}  // namespace uking::action
