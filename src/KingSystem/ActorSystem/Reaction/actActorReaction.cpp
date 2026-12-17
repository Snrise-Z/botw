#include "KingSystem/ActorSystem/Reaction/actActorReaction.h"

namespace ksys::reaction {

ActorReaction* ActorReaction::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) ActorReaction(arg);
}

ActorReaction::~ActorReaction() = default;

void ActorReaction::preCalc() {}

void ActorReaction::postCalc() {}

void ActorReaction::nullsub_7100EBF718() {}

}  // namespace ksys::reaction
