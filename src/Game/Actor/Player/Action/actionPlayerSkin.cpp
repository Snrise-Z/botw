#include "Game/Actor/Player/Action/actionPlayerSkin.h"

#include <cmath>

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerSkin::PlayerSkin(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: the compiler keeps the WaitTime parameter pointer in a different register;
// only register allocation differs.
void PlayerSkin::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 1;

    static_cast<uking::act::Player*>(mActor)->mActionTimer.reset(*mWaitTime_s);
    // std::fmin keeps the original's minNum semantics (a NaN operand is ignored).
    static_cast<uking::act::Player*>(mActor)->mSwordPullTimer.reset(std::fmin(*mWaitTime_s, 5.0f));

    static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = false;
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SquatWait", true, -1.0f);

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    if (auto* controller = mActor->getCharacterController())
        controller->setForm(static_cast<uking::act::Player*>(mActor)->mCrouchingFormIndex);
}

// NON_MATCHING: only register allocation and instruction scheduling differ.
void PlayerSkin::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (!static_cast<uking::act::Player*>(mActor)->mIsChildActorReady) {
        if (static_cast<uking::act::Player*>(mActor)->mSwordPullTimer.value >
            sead::Mathf::epsilon()) {
            static_cast<uking::act::Player*>(mActor)->mSwordPullTimer.update();
        } else {
            if (ksys::act::Attention::instance()->isCurrentAttActionCode(
                    ksys::act::AttActionCode::Skin)) {
                ksys::act::Attention::instance()->setAttentionTargetActionCode(
                    ksys::act::AttActionCode::Skin, nullptr);
            }
            static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = true;
        }
    }

    if (static_cast<uking::act::Player*>(mActor)->mActionTimer.value > sead::Mathf::epsilon()) {
        static_cast<uking::act::Player*>(mActor)->mActionTimer.update();
    } else {
        mIsASHoldEvent = true;
        if (uking::act::getAttentionActionCode() != ksys::act::AttActionCode::Skin)
            setFinished();
    }
}

void PlayerSkin::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->setForm(static_cast<uking::act::Player*>(mActor)->mStandingFormIndex);
}

void PlayerSkin::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
}

bool PlayerSkin::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
