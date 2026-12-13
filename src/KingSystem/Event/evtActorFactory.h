#pragma once

#include "KingSystem/Event/evtEvent.h"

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
class ActorManager;
class BaseProcLinkForEvent;
class EventFlowControl;
class MovieDemoStateBase;
class Query;

/// Creates the objects that belong to an event.
class ActorFactory {
public:
    /// Creates the object that tracks the state of the demo movie for the event.
    virtual MovieDemoStateBase* makeMovieDemoState(sead::Heap* heap) = 0;

    /// Creates the object that implements the event flow logic for @a event.
    virtual EventFlowControl* makeEventPlayer(const Event::InitArg& arg, Event* event) = 0;

    /// Creates an actor that is managed by `manager`.
    virtual Actor* makeActor(const ActorBinding* binding, ActorManager* manager,
                             sead::Heap* heap) = 0;

    /// Creates the action for `action` that belongs to `parent`.
    virtual ActionBase* makeAction(const evfl::ResAction* action, ActorBase* parent,
                                   sead::Heap* heap) = 0;

    /// Creates the query for `query` that belongs to `parent`.
    virtual Query* makeQuery(const evfl::ResQuery* query, ActorBase* parent, sead::Heap* heap) = 0;

    /// Returns whether the event described by `link` may be started even in the air.
    virtual bool canStartEventEvenInAir(BaseProcLinkForEvent* link) = 0;
};

}  // namespace ksys::evt
