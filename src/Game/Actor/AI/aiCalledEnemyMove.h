#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionMessageSenderCallCancelMaybe.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CalledEnemyMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(CalledEnemyMove, ksys::act::ai::Ai)
public:
    explicit CalledEnemyMove(const InitArg& arg);
    ~CalledEnemyMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void changeToApproachChild();
    void changeToWaitChild();
    void getPosInFrontOfCaller(sead::Vector3f* pos);

    // static_param at offset 0x38
    const float* mLostDist_s{};
    // static_param at offset 0x40
    const float* mWaitDist_s{};
    // dynamic_param at offset 0x48
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x50: asks the caller to cancel what it is currently doing.
    uking::action::MessageSenderCallCancelMaybe mMessageSender;
};
KSYS_CHECK_SIZE_NX150(CalledEnemyMove, 0x80);

}  // namespace uking::ai
