#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadAtomic.h>

#include "Game/MagneMgr.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace ksys::act {
class Actor;
}

namespace uking {

/// Returns whether the current map is CDungeon/Dungeon126.
bool isCurrentMapDungeon126();

/// The "magnesis" component of an actor. Tracks whether the actor is currently grabbed by the
/// Magnesis rune and lets the actor react to that state.
class MagneComponent {
    SEAD_RTTI_BASE(MagneComponent)

public:
    MagneComponent();
    virtual bool isMagneGrabbed() const;
    virtual void setMagneEnabled(bool enabled);
    virtual bool isMagneEnabled() const;
    virtual void init(ksys::act::Actor* actor);
    virtual void updateMagneGrabState();
    virtual void calcMagneGrab();
    virtual void updateMagneConnectEffectMtx();
    virtual bool isMagneGrabBlockedByContact() const;
    /// Writes the position the component is currently grabbing to @a pos. When @a out_valid is
    /// not null it is set to whether the position could be determined.
    virtual void getMagneGrabPos(sead::Vector3f* pos, bool* out_valid);
    virtual void startMagneGrab();
    virtual void requestCancelMagneGrab();
    virtual void cancelMagneGrabIfTarget_1();
    virtual void cancelMagneGrabIfTarget_0();
    virtual bool isMagneGrabActiveMaybe() const;
    virtual bool isPlayerStandingOnActorMaybe() const;
    virtual ~MagneComponent();

    /// Cancels the Magnesis grab if this component is the one the Magnesis rune is grabbing.
    void cancelMagneGrabIfTarget();
    /// Updates the terror radius of the awareness source from the actor's bounding box.
    void updateTerrorRadiusFromActorBoundsMaybe();
    /// Ends the grab of this component, restoring the state of the grabbed rigid bodies.
    /// @param grab_state The Magnesis rune's grab state.
    /// @param stop_sound Whether the catch sound should be stopped.
    void endMagneGrab(MagneMgr::GrabState* grab_state, s32 stop_sound);
    /// Recompute the "blocked by contact" and "player standing on actor" flags.
    void updateMagneContactFlags();
    /// Updates the Magnesis marker effects from @a grab_state.
    void updateMagneMarkerEffects(MagneMgr::GrabState* grab_state);
    /// Updates the Magnesis catch sounds from @a grab_state.
    void updateMagneCatchSounds(MagneMgr::GrabState* grab_state);
    /// Makes the actor the Magnesis rune's grabbed target and stores its state.
    void setUpGrabbedTarget();

    /// Applies the Magnesis force to the actor's main rigid body.
    void applyMagneForceToRigidBody(MagneMgr::GrabState* grab_state);
    /// Rotates the grabbed rigid body towards the player.
    void applyMagnesisRotationTowardPlayer(MagneMgr::GrabState* grab_state);
    /// Kills the Magnesis marker effects held by @a grab_state.
    void killMagneMarkerEffects(MagneMgr::GrabState* grab_state);
    /// Stops the Magnesis catch sound held by @a grab_state.
    /// @param play_release_sound Whether the release sound should be played as well.
    void stopMagneCatchSound(MagneMgr::GrabState* grab_state, bool play_release_sound);
    /// Handles an actor message sent to the owning actor.
    /// @return whether the message was handled.
    bool handleActorMessage(const ksys::Message* message);

    /* 0x08 */ ksys::act::Actor* mActor = nullptr;
    /* 0x10 */ sead::Atomic<u32> mFlags;
};
KSYS_CHECK_SIZE_NX150(MagneComponent, 0x18);

}  // namespace uking
