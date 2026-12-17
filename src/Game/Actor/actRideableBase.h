#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}
namespace ksys::as {
class ASList;
}
namespace ksys::phys {
class CharacterController;
}

namespace uking::act {

/// Controls the animation state machine (AS) of a rideable actor such as a horse.
class RideableBase {
    SEAD_RTTI_BASE(RideableBase)
public:
    class ASController {
    public:
        /// Returns the gear slot whose animation is currently playing, or 0 if none is.
        s32 getPlayingGearSlotMaybe();

        /// Requests the animation @a name on the controller's AS list. Returns whether the AS
        /// exists and could be requested.
        bool requestAS(const sead::SafeString& name, bool flag);

        /// Clears the gear that has been requested, unless it is already playing and @a force is
        /// false.
        void clearRequestedAS(bool force);

        /// Marks the AS controller so that the AS played by playASByName is applied forcefully.
        void requestASForce();

        // 0x00
        ksys::as::ASList* mASList;
        // 0x08
        u8 _8;
        /// The gear the horse is currently in.
        // 0x09
        u8 mCurrentGear;
        // 0x0a
        u8 _a;
        /// The gear that has been requested but not applied yet.
        // 0x0b
        u8 mRequestedGear;
        // 0x0c
        u8 _c[0x2e - 0x0c];
        // 0x2e
        s8 mGearSlot;
        // 0x2f
        u8 _2f[0x52 - 0x2f];
        /// Flags for the AS requests that are pending on this controller.
        // 0x52
        u16 mASRequestFlags;
    };

    /// Returns the gear slot to use for the current animation.
    s32 getGearSlotMaybe() {
        if (mASController.mCurrentGear != 0)
            return mASController.mGearSlot;
        return mASController.getPlayingGearSlotMaybe();
    }

    /// Resets the animation state machine and the motion of this rideable when an action ends.
    void resetASAndMotion();

    virtual ~RideableBase();

    virtual void init();
    virtual void resetOnEnterCalc();
    virtual void onActorInit();
    virtual void calc();
    virtual void updatePositionMaybe();
    virtual void updateAS();
    virtual void handleMessage(const ksys::Message& message);
    virtual void getMaxAllowedGear();
    virtual f32 getRunnableFramesAtGearTop();
    virtual void getJumpCheckers();
    /// @return a multiplier applied to the gear-top rate; 1 for a generic rideable.
    virtual f32 getGearTopRateMaybe();
    /// Receives the two jump values that the riding action (HorseRiddenByPlayer::startJump)
    /// passes when a rideable starts a jump: a parameter taken from the jump checker and the
    /// jump value tracked by the riding action. RideableHorse stores both and uses them to
    /// compute the vertical offset applied to the character controller while it is in the air;
    /// the default implementation ignores them.
    virtual void setJumpAirParamsMaybe(f32, f32);
    virtual void setAirTimeThreshold();

    // 0x08
    sead::Atomic<u32> mFlags;
    // 0x10
    void* _10;
    // 0x18
    ASController mASController;

    // 0x70: fields that have not been decompiled yet.
    u8 _70[0x148 - 0x70];  // 0x70
    /// Target position used by the animal move AI when following a nav mesh path.
    sead::Vector3f mMoveTargetPos;  // 0x148
    // 0x154: fields that have not been decompiled yet.
    u8 _154[0x168 - 0x154];  // 0x154
    /// The horse's maximum number of gear-top charges (spurs).
    s32 mGearTopChargeNum;   // 0x168
    u8 _16c[0x180 - 0x16c];  // 0x16c
};
KSYS_CHECK_SIZE_NX150(RideableBase, 0x180);

/// Sets the rideable's gear animation to @a gear, restricted to the gear @a gear_type.
void setAnimalGear(RideableBase* rideable, u64 gear_type, s32 gear);

/// Plays the AS with the given name on @a controller.
void playASByName(RideableBase::ASController* controller, const sead::SafeString& name);

/// Applies the animation-driven motion of @a as_list to @a cc using @a rideable's parameters.
void updateAnimalMotionFromAS(RideableBase* rideable, ksys::as::ASList* as_list,
                              ksys::phys::CharacterController* cc);

/// AS name requested when a rideable is falling.
extern const sead::SafeString cASNameRideableFall;
/// AS name requested when a rideable starts eating an item the rider is carrying.
extern const sead::SafeString cASNameRideableEatCarriedItem;
/// AS name played while a Lynel is being ridden.
extern const sead::SafeString cASNameRideableRodeo;

}  // namespace uking::act
