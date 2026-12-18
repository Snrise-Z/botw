#include "Game/Actor/Action/actionOnetimeMoveASPlay.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadStringUtil.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

OnetimeMoveASPlay::OnetimeMoveASPlay(const InitArg& arg)
    : OnetimeStopASPlay(arg), mSpeedVFR(0.0f), mFrontDir(0.0f, 0.0f, 0.0f) {}

OnetimeMoveASPlay::~OnetimeMoveASPlay() = default;

void OnetimeMoveASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopASPlay::enter_(params);

    mSpeedVFR.value = mSpeedVFR.prev_value = 0.0f;
    mActor->getMtx().getBase(mFrontDir, 2);
    if (*mIsChangable_s)
        mFlags.set(Flag::Changeable);
}

void OnetimeMoveASPlay::leave_() {
    OnetimeStopASPlay::leave_();
}

void OnetimeMoveASPlay::loadParams_() {
    OnetimeStopASPlay::loadParams_();
    getStaticParam(&mIsChangable_s, "IsChangable");
}

// NON_MATCHING: the compiler merges the two stores of the chained speed assignment into a single
// pair store and allocates the store base pointer to a different register. Codegen only.
void OnetimeMoveASPlay::calc_() {
    uking::ai::ASHoldEvent event;
    if (uking::ai::checkASHoldEventStart(mActor, 0x2f, &event, 0, 0)) {
        const f32 speed = sead::StringUtil::parseF32(event.mASName);
        const f32 duration = sead::Mathf::clampMin(event.mDuration, 1.0f);
        mSpeedVFR.value = mSpeedVFR.prev_value = speed / duration;
    } else if (uking::ai::checkASHoldEventActive(mActor, 0x2f, nullptr, 0, 0)) {
    } else {
        OnetimeStopASPlay::calc_();
        return;
    }

    if (auto* cc = mActor->getCharacterController()) {
        mSpeedVFR.updateStats();
        cc->setSpeed(mSpeedVFR.value * 30.0f);
        uking::act::setCharacterControllerFrontDir(cc, mFrontDir);
    }

    if (auto* cc = mActor->getCharacterController())
        uking::act::dampCharacterControllerAngularVelocity(cc, 0.1f);
}

}  // namespace uking::action
