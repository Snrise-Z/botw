#include "Game/Actor/AI/behaviorSetAttensionASEvent.h"

namespace uking::behavior {

SetAttensionASEvent::SetAttensionASEvent(const InitArg& arg) : Behavior(arg) {}

SetAttensionASEvent::~SetAttensionASEvent() = default;

bool SetAttensionASEvent::init_(sead::Heap* heap) {
    return true;
}

void SetAttensionASEvent::loadParams() {
    getString(&mAttKey, "AttKey");
}

}  // namespace uking::behavior
