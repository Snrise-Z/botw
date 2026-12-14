#pragma once

#include "KingSystem/Event/evtActor.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class InstParamPack;
}

namespace ksys::evt {
class ActorBinding;
struct ActorCreateArg;
class ActorManager;
class OrderParam;
}  // namespace ksys::evt

namespace uking::event {

/// An actor that belongs to an event flow. In addition to the base behaviour provided by
/// ksys::evt::ActorBase it knows how to set up the player's equipment, restore the game actors
/// that an event borrowed and create the actors that an event asks for.
class Actor : public ksys::evt::Actor {
    SEAD_RTTI_OVERRIDE(Actor, ksys::evt::ActorBase)
public:
    Actor(const ksys::evt::ActorBinding* binding, ksys::evt::ActorManager* manager,
          sead::Heap* heap);
    ~Actor() override;

    /// Creates the player equipment that the event requires when the actor is the player.
    bool updateSetup() override;

    /// Restores the game actors that this event actor borrowed while the event was running.
    void restoreActorAfterEvent(bool reset_physics, bool on_load) override;

    /// Sets up the game actors and equipment that the event actor supposed to represent.
    void prepareActorForEvent() override;

    /// Makes the actor described by `arg` exist in the world, either by reusing the player's
    /// owned horse/equipment or by requesting the actor creator to spawn it.
    void requestCreateActor(const sead::SafeString& name, sead::Heap* heap,
                            ksys::evt::ActorCreateArg* arg,
                            ksys::act::InstParamPack* params) override;

    /// Wakes up the actor this event actor is linked to, as well as the actor it is riding.
    void wakeUpActor() override;

    /// Ends the "Talk" / "NearActors" state that the event put the linked actor in.
    void finalizeTalkActorMaybe();

private:
    /// Links the player's owned horse (and its reins and saddle actors) to the event.
    void setupOwnedHorseActors();
};

KSYS_CHECK_SIZE_NX150(Actor, 0x1d0);

}  // namespace uking::event
