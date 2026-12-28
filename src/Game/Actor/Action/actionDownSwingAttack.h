#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class DownSwingAttack : public ActionEx {
    SEAD_RTTI_OVERRIDE(DownSwingAttack, ActionEx)
public:
    explicit DownSwingAttack(const InitArg& arg);
    ~DownSwingAttack() override;

    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /* 0x20 */ const float* mRotSpeed_s{};
    /* 0x28 */ const float* mStopSpeedRatio_s{};
    /* 0x30 */ const float* mStopRotSpeedRatio_s{};
    /* 0x38 */ const float* mJustAvoidCheckLength_s{};
    /* 0x40 */ const float* mJustAvoidCheckAngle_s{};
    /* 0x48 */ const int* mLoopTime_s{};
    /* 0x50 */ const int* mLoopTimeRand_s{};
    /* 0x58 */ const int* mWeaponIdx_s{};
    /* 0x60 */ sead::Vector3f* mTargetPos_d{};
    /* 0x68 */ const bool* mIsSpecialAttack_s{};
    /* 0x70 */ const float* mSpecialAttackRadius_s{};
    /* 0x78 */ const float* mSpineControlOffsetY_s{};

    enum class State : s32 { Inactive = -1, Start, Loop, End };

    /* 0x80 */ act::IgnoreSmallHitDamageCallback mDamageCallback;
    /* 0xa8 */ sead::Matrix33f mRotationMtx;
    /* 0xcc */ ksys::VFRValue mMoveSpeed{0.0f};
    /* 0xd8 */ ksys::VFRValue mRotationSpeed{0.0f};
    /* 0xe4 */ ksys::Timer mLoopTimer{0.0f, 0.0f};
    /* 0xf0 */ bool mStopRotation{};
    /* 0xf1 */ bool mAttackStarted{};
    /* 0xf2 */ bool mHasGroundHit{};
    /* 0xf4 */ sead::Vector3f mGroundHitPos{0.0f, 0.0f, 0.0f};
    /* 0x100 */ State mState = State::Inactive;

private:
    void rotateTowardsTarget();
};
KSYS_CHECK_SIZE_NX150(DownSwingAttack, 0x108);

}  // namespace uking::action
