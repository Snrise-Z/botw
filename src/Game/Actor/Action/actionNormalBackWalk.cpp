#include "Game/Actor/Action/actionNormalBackWalk.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

NormalBackWalk::NormalBackWalk(const InitArg& arg) : BackWalkBase(arg), mSpeedVFR(0.0f) {}

// NON_MATCHING: the base destructor is defined out-of-line, so the compiler emits a tail call to
// it instead of inlining the whole destructor chain; the behaviour is identical.
NormalBackWalk::~NormalBackWalk() = default;

bool NormalBackWalk::init_(sead::Heap* heap) {
    return BackWalkBase::init_(heap);
}

void NormalBackWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    BackWalkBase::enter_(params);

    const f32 speed = mActor->getVelocity().length();
    mSpeedVFR.value = mSpeedVFR.prev_value = speed;

    if (auto* cc = mActor->getCharacterController()) {
        // The controller speed is sqrt(3) times the actor's speed.
        cc->setSpeed(sead::Mathf::sqrt(speed * speed + speed * speed + speed * speed) * 30.0f);
        uking::act::setCharacterControllerFrontDir(cc, -mActor->getMtx().getBase(2));
    }
}

void NormalBackWalk::leave_() {
    BackWalkBase::leave_();
}

void NormalBackWalk::loadParams_() {
    BackWalkBase::loadParams_();
}

void NormalBackWalk::calc_() {
    BackWalkBase::calc_();
}

void NormalBackWalk::updateMoveWhileTurning(ksys::phys::CharacterController* cc) {
    mSpeedVFR.lerp(*mDecelRatio_s * *mSpeed_s, 0.1f);
    mSpeedVFR.updateStats();
    cc->setSpeed(mSpeedVFR.value * 30.0f);
    uking::act::setCharacterControllerFrontDir(cc, -mActor->getMtx().getBase(2));
}

// NON_MATCHING: the temporary lerp target is assigned to a different stack slot, so it is read and
// passed through a different address form; the calls and values are identical.
void NormalBackWalk::updateMove(ksys::phys::CharacterController* cc) {
    const f32 target_speed = *mSpeed_s;
    mSpeedVFR.lerp(target_speed, 0.08f);
    mSpeedVFR.updateStats();
    cc->setSpeed(mSpeedVFR.value * 30.0f);
    uking::act::setCharacterControllerFrontDir(cc, -mActor->getMtx().getBase(2));
}

}  // namespace uking::action
