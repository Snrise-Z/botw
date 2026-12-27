#include "Game/Actor/Action/actionAnimalElectricParalysis.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actRideable.h"

namespace uking::action {

AnimalElectricParalysis::AnimalElectricParalysis(const InitArg& arg)
    : HorseElectricParalysis(arg) {}

AnimalElectricParalysis::~AnimalElectricParalysis() = default;

bool AnimalElectricParalysis::init_(sead::Heap* heap) {
    return HorseElectricParalysis::init_(heap);
}

void AnimalElectricParalysis::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseElectricParalysis::enter_(params);
    if (mASName_s.isEmpty())
        return;

    if (mActor->getRideableUnchecked())
        act::playASByName(&mActor->getRideableUnchecked()->mASController, mASName_s);
    else
        playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
}

void AnimalElectricParalysis::leave_() {
    HorseElectricParalysis::leave_();
    ai::resumeActorBoneControl(mActor);
}

void AnimalElectricParalysis::loadParams_() {
    HorseElectricParalysis::loadParams_();
}

void AnimalElectricParalysis::calc_() {
    HorseElectricParalysis::calc_();
    if (mPauseTimer >= *mPauseDelayFrames_s)
        ai::pauseActorBoneControl(mActor);

    if (auto* actor = sead::DynamicCast<act::CombatActor>(mActor)) {
        if (!actor->hasElementState(4))
            setFinished();
    }
}

}  // namespace uking::action
