#include "Game/Actor/Action/actionAnimalFreeze.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actRideable.h"

namespace uking::action {

AnimalFreeze::AnimalFreeze(const InitArg& arg) : HorseFreeze(arg) {}

AnimalFreeze::~AnimalFreeze() = default;

bool AnimalFreeze::init_(sead::Heap* heap) {
    return HorseFreeze::init_(heap);
}

void AnimalFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseFreeze::enter_(params);
    if (mASName_s.isEmpty())
        return;

    if (mActor->getRideableUnchecked())
        act::playASByName(&mActor->getRideableUnchecked()->mASController, mASName_s);
    else
        playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
}

void AnimalFreeze::leave_() {
    HorseFreeze::leave_();
    ai::resumeActorBoneControl(mActor);
}

void AnimalFreeze::loadParams_() {
    HorseFreeze::loadParams_();
}

void AnimalFreeze::calc_() {
    HorseFreeze::calc_();
    if (mPauseTimer >= *mPauseDelayFrames_s)
        ai::pauseActorBoneControl(mActor);

    if (auto* actor = sead::DynamicCast<act::CombatActor>(mActor)) {
        if (!actor->hasElementState(3))
            setFinished();
    }
}

}  // namespace uking::action
