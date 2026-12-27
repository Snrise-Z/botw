#include "Game/Actor/AI/behaviorStopUpdateAwarenessBasePos.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

StopUpdateAwarenessBasePos::StopUpdateAwarenessBasePos(const InitArg& arg) : Behavior(arg) {}

StopUpdateAwarenessBasePos::~StopUpdateAwarenessBasePos() = default;

bool StopUpdateAwarenessBasePos::init_(sead::Heap* heap) {
    return true;
}

void StopUpdateAwarenessBasePos::enter() {
    if (auto* awareness = mActor->getAwareness())
        awareness->mEventFlags |= 0x10;
}

void StopUpdateAwarenessBasePos::calc() {}

void StopUpdateAwarenessBasePos::leave() {
    if (auto* awareness = mActor->getAwareness())
        awareness->mEventFlags &= ~0x10;
}

void StopUpdateAwarenessBasePos::loadParams() {}

}  // namespace uking::behavior
