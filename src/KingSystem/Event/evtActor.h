#pragma once

#include "KingSystem/Event/evtActorBase.h"

namespace sead {
class Heap;
}

namespace ksys::evt {

class ActorBinding;
class ActorManager;

/// An actor that belongs to an event.
class Actor : public ActorBase {
public:
    Actor(const ActorBinding* binding, ActorManager* manager, sead::Heap* heap)
        : ActorBase(binding, manager, heap) {}

    /// Initialises the actor for `binding`.
    bool init(const ActorBinding* binding, void* arg);
};

}  // namespace ksys::evt
