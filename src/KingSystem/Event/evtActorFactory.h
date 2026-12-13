#pragma once

namespace sead {
class Heap;
}

namespace evfl {
struct ResAction;
struct ResQuery;
}  // namespace evfl

namespace ksys::evt {

class ActionBase;
class Actor;
class ActorBase;
class ActorBinding;
class ActorBindings;
class ActorManager;
class Context;
class Event;
class EventFlowBase;
class Query;

/// Creates the objects that belong to an event.
class ActorFactory {
public:
    /// Creates the actor bindings for the event that belongs to `context`.
    virtual ActorBindings* createActorBindings(Context* context) = 0;

    /// Creates the flow implementation for `event` from the given initialisation data.
    virtual EventFlowBase* createEventFlowBase(const void* init_arg, Event* event) = 0;

    /// Creates an actor that is managed by `manager`.
    virtual Actor* createActor(const ActorBinding* binding, ActorManager* manager,
                               sead::Heap* heap) = 0;

    /// Creates the action for `action` that belongs to `parent`.
    virtual ActionBase* createAction(const evfl::ResAction* action, ActorBase* parent,
                                     sead::Heap* heap) = 0;

    /// Creates the query for `query` that belongs to `parent`.
    virtual Query* createQuery(const evfl::ResQuery* query, ActorBase* parent,
                               sead::Heap* heap) = 0;
};

}  // namespace ksys::evt
