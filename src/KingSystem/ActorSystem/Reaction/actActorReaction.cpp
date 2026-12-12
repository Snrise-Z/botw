#include "KingSystem/ActorSystem/Reaction/actActorReaction.h"

namespace ksys::reaction {

// NON_MATCHING: the two inherited interface vtable offsets differ by one slot because the
// reconstructed ksys::act::Actor vtable has one fewer virtual function than the original.
ActorReaction* ActorReaction::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) ActorReaction(arg);
}

ActorReaction::~ActorReaction() = default;

}  // namespace ksys::reaction
