#include "Game/Actor/AI/behaviorAwarenessScaleByASEvent.h"

#include <prim/seadStringUtil.h>
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

AwarenessScaleByASEvent::AwarenessScaleByASEvent(const InitArg& arg) : Behavior(arg) {}

AwarenessScaleByASEvent::~AwarenessScaleByASEvent() = default;

bool AwarenessScaleByASEvent::init_(sead::Heap* heap) {
    return true;
}

void AwarenessScaleByASEvent::enter() {}

void AwarenessScaleByASEvent::calc() {
    if (auto* rideable = mActor->getRideableUnchecked())
        rideable->updateAS();
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return;

    ksys::as::ASEvent event;
    f32 scale = 1.0f;
    const s32 count = mActor->getASList()->getNumSequences(0);
    for (s32 i = 0; i < count; ++i) {
        if (mActor->getASList()->isASFinished(0, i))
            continue;
        if (mActor->getASList()->invokeSequenceCallback(
                4, &event, 0, i, &ksys::as::getASEventForFourthSlot, 0, true) &&
            !sead::StringUtil::tryParseF32(&scale, event.mName))
            scale = 1.0f;
    }
    awareness->setSensorScale(scale);
}

void AwarenessScaleByASEvent::leave() {
    if (auto* awareness = mActor->getAwareness())
        awareness->setSensorScale(1.0f);
}

void AwarenessScaleByASEvent::loadParams() {}

}  // namespace uking::behavior
