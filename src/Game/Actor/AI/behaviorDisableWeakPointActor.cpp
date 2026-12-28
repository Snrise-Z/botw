#include "Game/Actor/AI/behaviorDisableWeakPointActor.h"

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::behavior {

DisableWeakPointActor::DisableWeakPointActor(const InitArg& arg)
    : Behavior(arg), mDisable(*mActor), mEnable(*mActor) {}

DisableWeakPointActor::~DisableWeakPointActor() = default;

bool DisableWeakPointActor::init_(sead::Heap* heap) {
    return true;
}

inline void DisableWeakPointActor::sendToWeakPoint(act::MessageSender& sender) {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return;

    const auto& key = mWeakPointKey;
    auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), key);
    if (link.hasProc())
        sender.sendMessageToProcLink(&link, true);
}

void DisableWeakPointActor::enter() {
    sendToWeakPoint(mDisable);
}

void DisableWeakPointActor::calc() {}

void DisableWeakPointActor::leave() {
    sendToWeakPoint(mEnable);
}

void DisableWeakPointActor::loadParams() {
    getString(&mWeakPointKey, "WeakPointKey");
}

}  // namespace uking::behavior
