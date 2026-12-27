#include "Game/Actor/AI/behaviorAwarenessScale.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::behavior {

AwarenessScale::AwarenessScale(const InitArg& arg) : Behavior(arg) {}

AwarenessScale::~AwarenessScale() = default;

bool AwarenessScale::init_(sead::Heap* heap) {
    return true;
}

void AwarenessScale::enter() {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return;

    const auto apply = [awareness](s32 index, const f32* const& factor) {
        if (*factor <= 0.0f)
            awareness->disableSensor(index);
        else
            awareness->setSensorScale(index, awareness->getSensorScale(index) * *factor);
    };
    apply(0, mSight);
    apply(1, mHearing);
    apply(2, mTerror);
    apply(3, mWorry);
}

void AwarenessScale::calc() {}

void AwarenessScale::leave() {
    if (mActor->getRootAi()->isActorDeletedOrDeleting())
        return;
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return;

    const auto restore = [awareness](s32 index, const f32* const& factor) {
        if (*factor <= 0.0f)
            awareness->enableSensor(index);
        else
            awareness->setSensorScale(index, awareness->getSensorScale(index) / *factor);
    };
    restore(0, mSight);
    restore(1, mHearing);
    restore(2, mTerror);
    restore(3, mWorry);
}

void AwarenessScale::loadParams() {
    getF32(&mSight, "Sight");
    getF32(&mHearing, "Hearing");
    getF32(&mTerror, "Terror");
    getF32(&mWorry, "Worry");
}

}  // namespace uking::behavior
