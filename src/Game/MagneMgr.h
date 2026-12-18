#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <thread/seadAtomic.h>

#include "Game/Actor/System/MessageReceiverMagneFollowRatio.h"
#include "Game/Screen.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"
#include "xlink2/xlink2HandleELink.h"
#include "xlink2/xlink2HandleSLink.h"

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
class BaseProc;
}  // namespace ksys::act

namespace ksys::phys {
class RigidBody;
}

namespace uking {

class MagneComponent;

/// Returns whether @a body is a metal rigid body, i.e. whether the Magnesis rune can grab it.
/// The body (0x71009059fc) has not been decompiled yet; only its signature is known.
bool isMetalRigidBody(ksys::phys::RigidBody* body);

/// The pose of an object that the Magnesis rune is grabbing: the object's position and the
/// half-extent of its bounding box, followed by its rotation.
class GrabbedPose {
public:
    /* 0x00 */ sead::Vector3f position;
    /* 0x0c */ sead::Vector3f halfExtent;
    /* 0x18 */ sead::Quatf rotation;
};
KSYS_CHECK_SIZE_NX150(GrabbedPose, 0x28);

/// Manages the Magnesis rune: tracks the target actor, the grab state and the force applied to
/// grabbed objects, and drives the focus/screen and connect effect while the rune is active.
class MagneMgr {
    SEAD_SINGLETON_DISPOSER(MagneMgr)

public:
    MagneMgr();
    ~MagneMgr();

    void init();

    /// Resets the grab and Magnesis force state.
    void resetState();
    /// Resets the grab and Magnesis force state; used when a stage is unloaded.
    void reset();

    void postCalc();

    /// Whether an object is currently held with Magnesis.
    bool isMagneGrabbing() const;

    /// Acquires the currently grabbed actor into @a accessor.
    void acquireGrabbedActor(ksys::act::ActorLinkConstDataAccess* accessor);

    void startMagneForce();
    void endMagneForce();

    /// Whether a grab cancel has been requested by the player.
    bool isMagneGrabCancelRequested() const;

    /// Whether @a pos is within the Magnesis force radius of the active force.
    bool isInMagneForceRadius(const sead::Vector3f& pos) const;

    /// Whether no object is grabbed, or the grabbed object is not keyframed and is far away.
    bool isNotGrabbingOrFarMaybe() const;

    /// The position of the active Magnesis force.
    const sead::Vector3f& getMagneForcePos() const;

    /// Marks the pending slot as grabbing.
    void notifyMagneGrabbed();
    /// Requests the cancellation of the grab in the pending slot.
    void requestCancelMagneGrab();
    /// Requests that the grab in the pending slot be forced off.
    void forceOffMagneGrabbed();

    /// Sets the position and radius of the force in the pending slot.
    void setMagneForcePosAndRadius(const sead::Vector3f& pos, f32 radius);

    /// Writes the Magnesis force damping and velocity rate to @a out.
    void getMagneForceDampAndVelRate(f32* out) const;
    /// Sets the Magnesis force damping and velocity rate from @a in.
    void setMagneForceDampAndVelRate(const f32* in);

    f32 getMaxMagneForceRange() const;
    void setMaxMagneForceRange(f32 range);

    void setPaused(bool paused);

    f32 getObjectTerror() const;
    void setObjectTerror(f32 terror);

    /// Whether @a actor is the actor currently targeted by the Magnesis rune.
    bool isMagneTargetActor(const ksys::act::Actor* actor) const;

    /// The position of the object currently grabbed by Magnesis.
    sead::Vector3f getGrabbedTargetPos() const;

    /// Sets whether the grabbed rigid body is keyframed.
    void setGrabbedBodyKeyframed(bool keyframed);

    /// Sets the position of the grabbed target.
    void setGrabbedTargetPos(const sead::Vector3f& pos);
    /// Sets the pose (position, bounds and rotation) of the grabbed target.
    void setGrabbedTargetPose(const GrabbedPose& pose);

    /// Sets the actor that the Magnesis force is applied to.
    void setMagneForceActor(ksys::act::BaseProc* proc);
    void resetMagneForceActor();
    /// Acquires the Magnesis force actor into @a accessor.
    void acquireMagneForceActor(ksys::act::ActorLinkConstDataAccess* accessor);

    /// The direction from the player to the active Magnesis force.
    sead::Vector3f getDirFromPlayerToMagneForcePos() const;

    /// Whether the Magnesis rune has a target actor.
    bool hasMagneTarget() const;
    /// The position of the actor targeted by the Magnesis rune.
    sead::Vector3f getMagneTargetPos() const;
    /// Whether a Magnesis target is currently in range.
    bool isMagneTargetInRange() const;

    void emitMagneConnectEffect();
    void setMagneConnectEffectMtx(const sead::Matrix34f& mtx, f32 radius);
    void fadeMagneConnectEffect();

    /// Casts a ray from @a start towards @a dir (scaled by @a dist) against the grabbed rigid body.
    bool raycastMagneTargetBody(ksys::act::BaseProcLink* link, const sead::Vector3f& start,
                                const sead::Vector3f& dir, sead::Vector3f* out, f32 dist);
    /// Casts a ray from @a start towards @a dir (scaled by @a dist) against the world.
    bool raycastEntityWorld(ksys::act::BaseProcLink* link, const sead::Vector3f& start,
                            const sead::Vector3f& dir, sead::Vector3f* out, f32 dist);

    /// Whether Magnesis is currently holding an object (as seen by the player state).
    bool isMagneGrabbingTarget() const { return mIsGrabbingTarget; }

    class GrabState {
    public:
        GrabState();

    private:
        friend class MagneComponent;

        /// Saved state of one of the grabbed actor's rigid bodies, restored by endMagneGrab.
        struct Slot {
            /* 0x00 */ f32 mGravityFactor;
            /* 0x04 */ f32 mFrictionScale;
            /* 0x08 */ f32 mRestitutionScale;
            /* 0x0c */ u32 mFlags = 0;
        };

        /* 0x000 */ Slot mSlots[16];
        /* 0x100 */ MessageReceiverMagneFollowRatio mFollowRatio;
        /* 0x138 */ xlink2::HandleELink mMagneMarkerGround;
        /* 0x148 */ xlink2::HandleELink mMagneMarkerLine1;
        /* 0x158 */ xlink2::HandleELink mMagneMarkerLine2;
        /* 0x168 */ xlink2::HandleSLink mMagneCatchSound;
        /// The grabbed actor's velocity when the grab started; used to modulate the catch sound.
        /* 0x178 */ sead::Vector3f mVelocityAtGrab;
        /// Cooldown before the "MagneCatchFast" sound may play again.
        /* 0x184 */ s32 mCatchFastCooldown;
        /// Index of the grabbed actor's basis vector that the player is closest to.
        /* 0x188 */ s32 mPlayerDirIndex;
        /* 0x18c */ sead::Vector3f mVec2;
        /* 0x198 */ sead::Matrix33f mRotationMtx;
        /* 0x1bc */ f32 mRotationZ;
        /* 0x1c0 */ f32 mRotationScale;
    };
    KSYS_CHECK_SIZE_NX150(GrabState, 0x1c8);

private:
    friend class MagneComponent;

    /// Clamps a grab-state slot index; out-of-range indices fall back to slot 0.
    static s32 slotIndex(s32 index) { return static_cast<u32>(index) < 2u ? index : 0; }

    /// The pose of the grabbed target.
    /* 0x020 */ GrabbedPose mGrabbedPose;
    /* 0x048 */ xlink2::HandleELink mConnectEffect;
    /* 0x058 */ Screen mScreen;
    /* 0x0a8 */ ksys::act::BaseProcLink mGrabbedActorLink;
    /* 0x0b8 */ ksys::act::BaseProcLink mMagneForceActorLink;
    /* 0x0c8 */ ksys::act::BaseProcLink mMagneTargetActorLink;
    /* 0x0d8 */ bool mIsGrabbing[2] = {};
    /* 0x0dc */ sead::Vector3f mMagneForcePos[2] = {sead::Vector3f::zero, sead::Vector3f::zero};
    /* 0x0f4 */ f32 mMagneForceRadius[2] = {};
    /* 0x0fc */ bool mGrabCancelRequested[2] = {};
    /* 0x0fe */ bool mGrabForceOffRequested[2] = {};
    /* 0x100 */ sead::Vector3f mGrabbedTargetPos = sead::Vector3f::zero;
    /* 0x10c */ sead::Vector3f mMagneTargetPos = sead::Vector3f::zero;
    /* 0x118 */ u64 _118 = 0;
    /* 0x120 */ f32 _120 = 0.0f;
    /* 0x124 */ f32 mMagneForceDamp = 0.1f;
    /* 0x128 */ f32 mMagneForceVelRate = 0.7f;
    /* 0x12c */ f32 _12c = 0.0f;
    /* 0x130 */ f32 mMaxMagneForceRange = 20.0f;
    /* 0x134 */ f32 mObjectTerror = 2.0f;
    /// Distance from the player to the grabbed object; compared against a threshold.
    /* 0x138 */ f32 mGrabbedTargetDistance = 0.0f;
    /* 0x13c */ u32 _13c = 0;
    /// Actor id of the actor currently targeted by the Magnesis rune; -1 when there is none.
    /* 0x140 */ u32 mTargetActorId = -1;
    /// Slot that requests are written to; swapped with mCurrentIndex every frame.
    /// Starts at -1 so the pending slot is only ever written through slotIndex()'s clamp.
    /* 0x144 */ s32 mPendingIndex = -1;
    /// Slot that reads use; swapped with mPendingIndex every frame.
    /* 0x148 */ s32 mCurrentIndex = 1;
    /* 0x150 */ GrabState mGrabState;
    /// The component of the actor that the Magnesis rune is currently grabbing.
    /* 0x318 */ sead::Atomic<MagneComponent*> mGrabbedComponent{};
    /* 0x320 */ ksys::phys::RigidBody* mGrabbedBody = nullptr;
    /* 0x328 */ bool mIsPaused = false;
    /* 0x329 */ bool mIsTargetInRange = false;
    /* 0x32a */ bool mCanActivateRune = false;
    /* 0x32b */ bool mIsMagneActive = false;
    /// Set while the targeted actor's rigid body is keyframed.
    /* 0x32c */ bool mGrabbedBodyIsKeyframed = false;
    /* 0x32d */ bool mIsGrabbingTarget = false;
    /* 0x32e */ bool mWasRuneSelected = false;
    /* 0x32f */ bool mGrabbedBodyKeyframed = false;
    /* 0x330 */ bool mIsGrabbingSnapshot = false;
    /* 0x331 */ bool mIsMagneForceActive = false;
    /* 0x332 */ u8 _332[0x6] = {};
};
KSYS_CHECK_SIZE_NX150(MagneMgr, 0x338);

}  // namespace uking
