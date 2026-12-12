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
    Actor(const ActorBinding* binding, void* arg, sead::Heap* heap);

    /// Initialises the actor for `binding`.
    bool init(const ActorBinding* binding, void* arg);

private:
    ActorManager* mManager = nullptr;  // 0x110
};

}  // namespace ksys::evt
