#pragma once

#include <math/seadMatrix.h>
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
class ActorManager;
class ActionBase;
class BaseProcLinkForEvent;
class Event;
class EventFlowControl;
class MovieDemoStateBase;
class Query;
}  // namespace ksys::evt

namespace uking::event {

/// Handles the custom queries that the event system makes through the event flow runtime.
int gameEventSystemQueryHandler(const evfl::QueryArg& arg);

/// Returns the name of the currently active event, or an empty string if no event is running.
/// The body (0x71008bb878) has not been decompiled yet; only its signature is known.
const sead::SafeString& getActiveEventName();

/// The actor factory used by the event system. It creates the actors, actions and queries that
/// belong to an event flow.
class GameEventSystem : public ksys::evt::ActorFactory {
public:
    GameEventSystem() = default;

    ksys::evt::MovieDemoStateBase* makeMovieDemoState(sead::Heap* heap) override;
    ksys::evt::EventFlowControl* makeEventPlayer(const ksys::evt::Event::InitArg& arg,
                                                 ksys::evt::Event* event) override;
    ksys::evt::Actor* makeActor(const ksys::evt::ActorBinding* binding,
                                ksys::evt::ActorManager* manager, sead::Heap* heap) override;
    ksys::evt::ActionBase* makeAction(const evfl::ResAction* action, ksys::evt::ActorBase* parent,
                                      sead::Heap* heap) override;
    ksys::evt::Query* makeQuery(const evfl::ResQuery* query, ksys::evt::ActorBase* parent,
                                sead::Heap* heap) override;
    bool canStartEventEvenInAir(ksys::evt::BaseProcLinkForEvent* link) override;

    /// Looks up the start position @a pos_name of @a stage_name and builds its transformation
    /// matrix, leaving the translation in the matrix's last column.
    virtual bool getMapStartPosMtx(sead::Matrix34f* mtx, const sead::SafeString& stage_name,
                                   const sead::SafeString& pos_name);

    /// Updates the event system and sets the fade colour from the state of the fade screens.
    virtual void calcEventSystemAndFadeColor();

    /// Starts the rumble pattern @a pattern for @a length frames, or stops rumbling if @a pattern
    /// is negative.
    virtual void startOrStopRumble(s32 pattern, s32 length);
};

}  // namespace uking::event
