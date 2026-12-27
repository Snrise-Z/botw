#include "Game/Actor/Action/actionFlyingCharacterFreeze.h"

#include "Game/Actor/actCombatActor.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

FlyingCharacterFreeze::FlyingCharacterFreeze(const InitArg& arg)
    : FlyingCharacterFreeFallBase(arg) {}

bool FlyingCharacterFreeze::init_(sead::Heap* heap) {
    return FlyingCharacterFreeFallBase::init_(heap);
}

void FlyingCharacterFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    FlyingCharacterFreeFallBase::enter_(params);
    if (auto* list = mActor->getASList())
        list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);
    if (auto* cc = mActor->getCharacterController())
        cc->setMotionType(ksys::act::MotionType::Hover);
    mStopTimer.reset(*mStopTime_s);
    if (auto* xlink = mActor->getXLink())
        xlink->mFlags |= u32(ksys::xlink::ActorEffects::Flag::Frozen);
}

void FlyingCharacterFreeze::leave_() {
    FlyingCharacterFreeFallBase::leave_();
    if (auto* list = mActor->getASList())
        list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 1.0f);
    if (auto* xlink = mActor->getXLink())
        xlink->mFlags &= ~u32(ksys::xlink::ActorEffects::Flag::Frozen);
}

void FlyingCharacterFreeze::loadParams_() {
    FlyingCharacterFreeFallBase::loadParams_();
    getStaticParam(&mStopTime_s, "StopTime");
}

void FlyingCharacterFreeze::calc_() {
    FlyingCharacterFreeFallBase::calc_();
}

// NON_MATCHING: The element test result is inverted directly instead of branching on it.
bool FlyingCharacterFreeze::isFinished() const {
    if (auto* actor = sead::DynamicCast<act::CombatActor>(mActor))
        return !actor->hasElementState(3);
    return false;
}

// NON_MATCHING: The two motion state exits share the stack teardown and use a smaller frame.
void FlyingCharacterFreeze::calcInAir(ksys::phys::CharacterController* cc) {
    if (!(mStopTimer.value <= sead::Mathf::epsilon())) {
        mStopTimer.update();
        act::dampCharacterControllerLinearVelocity(cc, 0.0f);
        act::dampCharacterControllerAngularVelocity(cc, 0.0f);
    } else if (cc->getState() != s32(ksys::act::MotionType::InAir)) {
        cc->setMotionType(ksys::act::MotionType::InAir);
    }
}

}  // namespace uking::action
