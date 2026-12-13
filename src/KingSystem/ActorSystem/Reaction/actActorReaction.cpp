#include "KingSystem/ActorSystem/Reaction/actActorReaction.h"

namespace ksys::reaction {

ActorReaction* ActorReaction::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) ActorReaction(arg);
}

ActorReaction::~ActorReaction() = default;

void ActorReaction::calcMaybe() {}

void ActorReaction::updatePositionMaybe() {}

void ActorReaction::m148() {}

}  // namespace ksys::reaction
