#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
class BaseProc;
}  // namespace ksys::act

namespace ksys::phys {
class HavokAI;
class NavMeshCharacter;
}

namespace uking::act {

/// Ride information for a rider: tracks and controls the actor that is being ridden (a horse or
/// a Motorcycle) and detaches the rider from it again. Riders such as the player and NPCs own
/// one of these.
class HorseRideInfo {
    SEAD_RTTI_BASE(HorseRideInfo)
public:
    explicit HorseRideInfo(ksys::act::Actor* owner) : mOwner(owner) {}
    virtual ~HorseRideInfo();

    /// Removes the bone handles that keep the rider attached to the mount.
    virtual void unbindBoneHandles() {}
    /// Called before the rider is attached to the actor accessed by @a access.
    virtual bool onRide(ksys::act::ActorLinkConstDataAccess* access) { return true; }
    /// Called before the rider is detached from the mount.
    virtual void onUnride() {}
    virtual bool init() { return true; }
    virtual void stopRotation() {}
    virtual void calc() {}

    /// Makes @a actor the mount and attaches the owner to it.
    bool rideActor(ksys::act::Actor* actor);
    /// Makes the actor linked by @a link the mount and attaches the owner to it.
    bool rideActorByLink(ksys::act::BaseProcLink* link);
    /// Detaches the owner from the mount.
    void unride();
    /// (Re)initialises the ride information and the owner's attachment state.
    bool initRideInfo();
    /// Resets the ride information and stops the mount's rotation.
    void reset();
    void preCalc();
    /// Forwards the event join request @a request to the mount, if there is one.
    void forwardEventJoinRequestToRideActor(void* request);

    /// The rider that owns this ride information.
    /* 0x08 */ ksys::act::Actor* mOwner;
    /// The rider's Havok AI system, saved while the rider is attached to the mount.
    /* 0x10 */ ksys::phys::HavokAI* mHavokAI = nullptr;
    /// Link to the actor that is being ridden.
    /* 0x18 */ ksys::act::BaseProcLink mRiddenActorLink;
    /// The nav mesh character used by the mount, if any.
    /* 0x28 */ ksys::phys::NavMeshCharacter* mMountNavMeshCharacter = nullptr;
    /// Ride state; bit 0 is set while the rider is attached to the mount.
    /* 0x30 */ u16 mRideState = 0;

private:
    /// Attaches the owner to the actor accessed by @a access. @a already_riding is true if the
    /// owner has already been attached to that actor.
    bool tryAttachToRideActor(ksys::act::ActorLinkConstDataAccess* access, bool already_riding);
};
KSYS_CHECK_SIZE_NX150(HorseRideInfo, 0x38);

}  // namespace uking::act
