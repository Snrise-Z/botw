#include "Game/Actor/AI/behaviorEmitCreateDeleteEffect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::behavior {

namespace {
constexpr auto cEmitOnCreate = static_cast<ksys::act::Actor::ActorFlag>(0x35);
constexpr auto cEmitOnDelete = static_cast<ksys::act::Actor::ActorFlag>(0x36);
}  // namespace

EmitCreateDeleteEffect::EmitCreateDeleteEffect(const InitArg& arg) : Behavior(arg) {}

bool EmitCreateDeleteEffect::init_(sead::Heap* heap) {
    return true;
}

void EmitCreateDeleteEffect::enter() {
    if (mActor->checkFlag(cEmitOnCreate) && !mEffectName.isEmpty())
        ksys::xlink::xlinkSearchAndEmit(mActor, mEffectName.cstr(), ksys::xlink::SearchType::Both,
                                        nullptr);
}

void EmitCreateDeleteEffect::calc() {
    if (mActor->checkFlag(cEmitOnDelete) && !mEffectName.isEmpty())
        ksys::xlink::xlinkSearchAndEmit(mActor, mEffectName.cstr(), ksys::xlink::SearchType::Both,
                                        nullptr);
}

void EmitCreateDeleteEffect::leave() {}

void EmitCreateDeleteEffect::loadParams() {
    getString(&mEffectName, "EffectName");
}

}  // namespace uking::behavior
