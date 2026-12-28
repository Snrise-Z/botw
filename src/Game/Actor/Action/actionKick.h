#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "Game/Actor/actMoveTrigger.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class Kick : public ActionEx {
    SEAD_RTTI_OVERRIDE(Kick, ActionEx)
public:
    explicit Kick(const InitArg& arg);
    ~Kick() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mPower_s{};
    // static_param at offset 0x28
    const float* mUpRate_s{};
    // static_param at offset 0x30
    const float* mDirAngle_s{};
    // static_param at offset 0x38
    const float* mCanKickArea_s{};
    // static_param at offset 0x40
    const float* mRotSpeed_s{};
    // dynamic_param at offset 0x48
    ksys::act::BaseProcLink* mTargetActor_d{};

    enum class State : s32 { Aiming, Recovery };

    /* 0x50 */ bool mKickSucceeded{};
    /* 0x54 */ State mState = State::Aiming;
    /* 0x58 */ sead::Matrix33f mRotationMtx;
    /* 0x7c */ ksys::VFRValue mRotationSpeed;
    /* 0x88 */ act::MoveTrigger mMoveTrigger;

private:
    void rotateTowardTarget();
};
KSYS_CHECK_SIZE_NX150(Kick, 0xa8);

}  // namespace uking::action
