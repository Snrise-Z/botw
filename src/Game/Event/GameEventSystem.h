#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Event/evtActorFactory.h"

namespace sead {
class Heap;
}

namespace evfl {
struct QueryArg;
struct ResAction;
struct ResQuery;
}  // namespace evfl

namespace ksys::evt {
class Actor;
class ActorBase;
class ActorBinding;
class ActorBindings;
class ActorManager;
class ActionBase;
class BaseProcLinkForEvent;
class Event;
class EventFlowBase;
class Query;
}  // namespace ksys::evt

namespace uking::event {

/// Handles the custom queries that the event system makes through the event flow runtime.
int gameEventSystemQueryHandler(const evfl::QueryArg& arg);

/// The actor factory used by the event system. It creates the actors, actions and queries that
/// belong to an event flow.
class GameEventSystem : public ksys::evt::ActorFactory {
public:
    GameEventSystem() = default;

    ksys::evt::ActorBindings* createActorBindings(sead::Heap* heap) override;
    ksys::evt::EventFlowBase* createEventFlowBase(const void* init_arg,
                                                  ksys::evt::Event* event) override;
    ksys::evt::Actor* createActor(const ksys::evt::ActorBinding* binding,
                                  ksys::evt::ActorManager* manager, sead::Heap* heap) override;
    ksys::evt::ActionBase* createAction(const evfl::ResAction* action, ksys::evt::ActorBase* parent,
                                        sead::Heap* heap) override;
    ksys::evt::Query* createQuery(const evfl::ResQuery* query, ksys::evt::ActorBase* parent,
                                  sead::Heap* heap) override;
    bool canStartEventEvenInAir(ksys::evt::BaseProcLinkForEvent* link) override;
};

}  // namespace uking::event
