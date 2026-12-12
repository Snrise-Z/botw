#pragma once

namespace sead {
class Heap;
}

namespace ksys::evt {

class Actor;
class ActorBase;
class ActorBinding;
class ActorManager;

/// Creates the actors that belong to an event.
class ActorFactory {
public:
    virtual ~ActorFactory();

    /// Creates an actor that is managed by `manager`.
    virtual Actor* createActor(const ActorBinding* binding, ActorManager* manager,
                               sead::Heap* heap) = 0;

    /// Creates a child actor that belongs to `parent`.
    virtual Actor* createChildActor(const ActorBinding* binding, ActorBase* parent,
                                    sead::Heap* heap) = 0;
};

}  // namespace ksys::evt
