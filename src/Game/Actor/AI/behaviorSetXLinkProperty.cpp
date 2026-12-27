#include "Game/Actor/AI/behaviorSetXLinkProperty.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::behavior {

SetXLinkProperty::SetXLinkProperty(const InitArg& arg) : Behavior(arg) {}

SetXLinkProperty::~SetXLinkProperty() = default;

bool SetXLinkProperty::init_(sead::Heap* heap) {
    return true;
}

void SetXLinkProperty::enter() {
    auto* effects = mActor->getXLink();
    if (effects && *mPropertyIndex == 0)
        effects->setPropertyValue(27, *mValue, false);
}

void SetXLinkProperty::calc() {}

void SetXLinkProperty::leave() {
    auto* effects = mActor->getXLink();
    if (effects && *mPropertyIndex == 0)
        effects->setPropertyValue(27, *mResetValue, false);
}

void SetXLinkProperty::loadParams() {
    getS32(&mPropertyIndex, "PropertyIndex");
    getF32(&mValue, "Value");
    getF32(&mResetValue, "ResetValue");
}

}  // namespace uking::behavior
