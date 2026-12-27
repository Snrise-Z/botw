#pragma once

#include <cstdarg>

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include "Game/Actor/actAnimalGearSpeedRecord.h"
#include "Game/Actor/actGearASFrameRange.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}
namespace ksys::as {
class ASList;
}
namespace ksys::act {
class Actor;
}
namespace ksys::phys {
class CharacterController;
}

namespace uking::act {

class HorseJumpChecker;

/// The animation-driven speeds used when the rideable has no speed record or when the gear is 0.
extern sead::Vector2f sDefaultGearSpeed;

/// Controls the animation state machine (AS) of a rideable actor such as a horse.
class RideableBase {
    SEAD_RTTI_BASE(RideableBase)
public:
    class ASController {
    public:
        ASController();

        /// Attaches the controller to the AS list @a as_list and resets the remembered gear
        /// animations.
        void init(ksys::as::ASList* as_list);

        /// With no nonzero request, use the gear that is still playing.
        s32 getRequestedOrCurrentGear() const {
            return mRequestedGear != 0 ? mRequestedGear : mCurrentGear;
        }

        bool isChangingGear() const {
            return (mCurrentGear != mRequestedGear || mGearType != mRequestedGearType) &&
                   mGearTransitionTimer > 0.0f;
        }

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

        /// Clears the pending AS when its name is one of the names in the NULL-terminated
        /// variable argument list @a args; the first name is @a name. Marks an AS request as
        /// pending when the AS that is currently playing is one of the names.
        void clearPendingASIfNamedMaybe(const char* name, va_list args);

        /// Cancels the requested AS unless its name is one of the names in the NULL-terminated
        /// variable argument list @a args; the first name is @a name. Marks an AS request as
        /// pending when the AS that is currently playing is not one of the names.
        void cancelRequestedASByNames(const char* name, va_list args);

        /// Whether the pending AS is one of the names in the NULL-terminated variable argument
        /// list @a args; the first name is @a name.
        bool isRequestedASAnyOf(const char* name, va_list args);

        /// Updates the animation state machine of the rideable.
        /// @param frameScale   scale applied to the frame value of the gear animations
        /// @param gearRate     scale applied to the gear-top ramp
        /// @param useGearTop   whether the gear-top slot may be started
        /// @param resetGearSlot whether the gear slot animation must be reset even when the gear
        ///                      did not change
        void update(f32 frameScale, f32 gearRate, bool useGearTop, bool resetGearSlot);

        /// Resets the gear animations and the gear-top ramp. @a clearRequestedGear also drops the
        /// gear that has been requested.
        void reset(bool clearRequestedGear, bool immediate);

        /// Requests the gear @a gear of move type @a gear_type, blending it in over
        /// @a transitionDuration frames.
        void requestGearAS(u32 gear_type, s32 gear, f32 transitionDuration);

        /// Starts the gear-top ramp of @a checker with the given ramp rate, ramp timer and jump
        /// strength. @a out receives whether the jump is treated as a strong one. Returns whether
        /// the request was accepted.
        bool requestJump(HorseJumpChecker* checker, f32 gearTopTimerRate, f32 gearTopTimer,
                         f32 gearTopJumpParam, bool* out);

        /// Drops the gear-top ramp and its jump checker.
        void clearJump();

        /// Whether the current frame of the gear animation lies in the jump frame range of
        /// @a checker, extended by @a margin on both ends.
        bool isInJumpFrameRange(f32 margin, HorseJumpChecker* checker);

        /// Returns the frame of the animation of the gear slot.
        f32 getGearSlotFrame();

        /// Returns the end frame of the animation of the gear slot.
        f32 getGearSlotEndFrame();

        /// Returns the frame rate of the animation of the gear slot.
        f32 getGearSlotFrameRate();

        /// Resets the animation on the sequence at (@a seq_set, @a seq_idx). @a immediate
        /// requests the sequence to be reset without waiting for the animation to end.
        void resetSlot(s32 seq_set, s32 seq_idx, bool immediate);

        /// Resets the animation on the sequence at (@a seq_set, @a seq_idx) immediately.
        void resetSlotImmediate(s32 seq_set, s32 seq_idx);

        /// Plays the animation @a name, synchronising the sequence at (@a slot, @a hybrid_slot)
        /// with the sequence at (@a seq_bank, @a seq_bank2).
        void playASOnSlot(const sead::SafeString& name, s32 slot, s32 hybrid_slot, s32 seq_bank,
                          s32 seq_bank2);

        /// Plays the animation @a name on the sequence at (@a seq_set, @a slot).
        void setASOnSlot(const sead::SafeString& name, s32 seq_set, s32 slot);

        /// Advances the gear-top ramp by @a value.
        void updateGearAS(f32 value);

        /// Requests the sub slot animations to be synchronised with the gear slots on the next
        /// update.
        void requestSubSlotResync();

        /// Synchronises the animation of the sub slot with the gear slots.
        void syncSubSlotAS();

        /// Sets the weight of the animation of @a seq_idx on the main sequence set; the sub slot
        /// set follows when this controller uses one.
        void setGearSlotWeight(s32 seq_idx, f32 weight);

        // 0x00
        ksys::as::ASList* mASList;
        /// The animal move type that is currently applied.
        // 0x08
        u8 mGearType;
        /// The gear the horse is currently in.
        // 0x09
        u8 mCurrentGear;
        /// The animal move type that has been requested but not applied yet.
        // 0x0a
        u8 mRequestedGearType;
        /// The gear that has been requested but not applied yet.
        // 0x0b
        u8 mRequestedGear;
        /// Timer of the blend between two gears, in frames.
        // 0x0c
        f32 mGearTransitionTimer;
        /// Duration of the blend between two gears, in frames.
        // 0x10
        f32 mGearTransitionDuration;
        // 0x14: not touched by the decompiled code yet.
        u32 _14;
        /// Checks the jump arc of the horse.
        // 0x18
        HorseJumpChecker* mJumpChecker;
        /// Timer of the gear-top ramp, in frames; negative while no ramp is running.
        // 0x20
        f32 mGearTopTimer;
        /// Rate at which the gear-top ramp's timer advances.
        // 0x24
        f32 mGearTopTimerRate;
        /// Strength of the jump that starts a gear-top ramp, between 0 and 1.
        // 0x28
        f32 mGearTopJumpParam;
        /// State of the gear-top ramp.
        // 0x2c
        u8 mGearTopASState;
        /// State of the sub slot animation.
        // 0x2d
        u8 mSubSlotState;
        /// The gear slot (1 or 2) that the gear animations are played on.
        // 0x2e
        s8 mGearSlot;
        /// The gear that was current when the gear-top AS was requested; 3 while none was.
        // 0x2f
        u8 mGearAtASRequest;
        /// The AS that is currently requested.
        // 0x30
        sead::SafeString mCurrentASName;
        /// The AS that has been requested and is waiting to be played.
        // 0x40
        sead::SafeString mPendingASName;
        /// The slot that mCurrentASName was played on.
        // 0x50
        s8 mCurrentASSlot;
        /// The slot that the pending AS should be played on.
        // 0x51
        s8 mPendingASSlot;
        /// Flags for the AS requests that are pending on this controller.
        // 0x52
        u16 mASRequestFlags;
        /// The AS name that is playing on each of the three gear slots.
        // 0x58
        sead::SafeArray<sead::SafeString, 3> mSlotASNames;
    };
    KSYS_CHECK_SIZE_NX150(ASController, 0x88);

    /// Returns the animation-driven speed parameters of @a gear for the animal move type
    /// @a gear_type. Falls back to the default parameters when @a gear is 0 or when the actor has
    /// no speed record.
    const sead::Vector2f& getGearSpeed(s32 gear, s32 gear_type) const {
        if (gear == 0 || !mGearSpeedRecord)
            return sDefaultGearSpeed;
        if (gear_type >= mNumGearTypes)
            gear_type = 0;
        return mGearSpeedRecord->mGearTypes[gear_type].mGears[gear - 1];
    }

    /// Returns the gear slot to use for the current animation.
    s32 getGearSlotMaybe() {
        if (mASController.mCurrentGear != 0)
            return mASController.mGearSlot;
        return mASController.getPlayingGearSlotMaybe();
    }

    /// Restores the wait animation flag from the actor's parameters (0x7100e63424).
    void updateFlagFromGParamMaybe();

    /// Updates movement and turning, limiting both gears to the allowed maximum (0x7100e63560).
    bool updateMoveToDir(u64 gear_type, s32 gear, s32 min_gear, const sead::Vector3f& dir,
                         u32 turn_mode);

    /// Requests a temporary cap of gear 1 or 2. Only a longer request replaces its reason.
    void requestGearLimit(s32 gear, f32 frames, u32 reason);
    /// The gear 1 cap takes precedence when both limits are active.
    u32 getGearLimitReason() const;

    /// Except for stopping, downshift by at most one gear and enter gear 4 only from gear 3 or up.
    s32 calcAllowedGear(s32 gear) const;

    /// Resets the animation state machine and the motion of this rideable when an action ends.
    void resetASAndMotion();

    /// Makes the rideable look at @a pos. @a reference is the position the look-at direction is
    /// resolved against, or null to use the rideable's own position. @a flags selects the
    /// interpolation mode.
    void setLookAtPos(const sead::Vector3f& pos, const sead::Vector3f* reference, u32 flags);

    /// Clears the pending AS when its name is one of the NULL-terminated names that follow
    /// @a name. Forwards to the AS controller.
    void clearPendingASIfNamedMaybe(const char* name, ...);
    /// Cancels matching AS requests on the controller. The name list ends with a null pointer.
    void cancelRequestedASByNames(const char* name, ...);

    /// Checks the pending AS against a null-terminated list of names.
    bool isRequestedASAnyOf(const char* name, ...);

    virtual ~RideableBase();

    virtual void init();
    virtual void resetOnEnterCalc();
    virtual void onActorInit();
    virtual void calc();
    virtual void updatePositionMaybe();
    virtual void updateAS();
    virtual void handleMessage(const ksys::Message& message);
    virtual s32 getMaxAllowedGear(s32 gear_type);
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
    /// Actor that owns this component, assigned during initialization.
    ksys::act::Actor* mActor;  // 0x10
    // 0x18
    ASController mASController;

    // 0xa0: fields that have not been decompiled yet.
    u8 _a0[0x130 - 0xa0];  // 0xa0
    /// The animal move type (gear type) whose animation-driven speeds are used by the AI.
    s32 mGearType;  // 0x130
    /// The gear level requested by a gear command message or by the chase AI; 0 when none has
    /// been requested.
    s32 mGearCommand;  // 0x134
    /// The two temporary gear caps count down independently, in frames.
    f32 mGear1LimitTimer = 0.0f;
    f32 mGear2LimitTimer = 0.0f;
    u32 mGear1LimitReason = 0;
    u32 mGear2LimitReason = 0;
    /// Target position used by the animal move AI when following a nav mesh path.
    sead::Vector3f mMoveTargetPos;  // 0x148
    /// Scale applied to the animal unit's animation speeds; set by AI that drives the animal.
    f32 mAnimalUnitRate;  // 0x154
    // 0x158: fields that have not been decompiled yet.
    u8 _158[0x164 - 0x158];  // 0x158
    /// Scale applied to the animation-driven speeds (the "BasePlayRate" animal unit parameter).
    f32 mBasePlayRate;  // 0x164
    /// Maximum gear (AnimalUnit.GearMaxNum), not the horse's spur count. The UI uses this
    /// field to check whether gear 4 is available.
    s32 mGearTopChargeNum;   // 0x168
    u8 _16c[0x170 - 0x16c];  // 0x16c
    /// The "AnimalUnitSpeed" record of this actor, or null if it has none.
    const AnimalGearSpeedRecord* mGearSpeedRecord;  // 0x170
    /// The number of animal move types (gear types) in #mGearSpeedRecord.
    s32 mNumGearTypes;       // 0x178
    u8 _17c[0x180 - 0x17c];  // 0x17c
};
KSYS_CHECK_SIZE_NX150(RideableBase, 0x180);

/// Sets the rideable's gear animation to @a gear, restricted to the gear @a gear_type.
void setAnimalGear(RideableBase* rideable, u64 gear_type, s32 gear);

/// Plays the AS with the given name on @a controller.
void playASByName(RideableBase::ASController* controller, const sead::SafeString& name);

/// Applies the animation-driven motion of @a as_list to @a cc using @a rideable's parameters.
void updateAnimalMotionFromAS(RideableBase* rideable, ksys::as::ASList* as_list,
                              ksys::phys::CharacterController* cc);

/// Syncs the frame of @a as_list to the gear animation on slot @a slot of the rideable accessed by
/// @a actor. A negative @a gear keeps the gear that is currently playing.
void syncASFrameToRideableGearSlot(ksys::as::ASList* as_list, ksys::act::Actor* actor, s32 slot,
                                   s32 seq_bank, s32 gear);

/// Requests the AS the horse should play while the rodeo is being made to stop, and updates the
/// rideable's ride state flags accordingly. @a force_wait_as skips the check that the wait AS is
/// already playing; @a is_gear_top and @a was_at_gear_top come from Rideable::ProcLink::mFlags.
void updateHorseStopAS(ksys::act::Actor* actor, bool force_wait_as, bool is_gear_top,
                       bool was_at_gear_top);

/// Triggers the rumble effects attached to the AS events of @a as_list.
void triggerRumbleFromASEvents(ksys::as::ASList* as_list);

/// @return whether the hold event of the animation on slot 0 of @a as_list is currently active.
bool isASHoldEventActiveOnSlot0(ksys::as::ASList* as_list);

/// AS name requested when a rideable is falling.
extern const sead::SafeString cASNameRideableFall;
/// AS name requested when a rideable starts eating an item the rider is carrying.
extern const sead::SafeString cASNameRideableEatCarriedItem;
/// AS name played while a rideable is eating an item off the ground.
extern const sead::SafeString cASNameRideableEat;
/// AS name played while a Lynel is being ridden.
extern const sead::SafeString cASNameRideableRodeo;
/// AS name played when a rideable is startled.
extern const sead::SafeString cASNameRideableSurprised;
/// AS names used for a rideable backing up or moving sideways.
extern const sead::SafeString cASNameRideableMoveBack;
extern const sead::SafeString cASNameRideableMoveShift;
/// AS name played when the rideable takes damage.
extern const sead::SafeString cASNameRideableDamage;
/// AS name played when the rideable rears up.
extern const sead::SafeString cASNameRideableCourbette;
/// AS name played while a horse performs the courbette needed to throw off its rider.
extern const sead::SafeString cASNameRideableCourbetteForRodeo;
/// AS name played while the rideable is dying.
extern const sead::SafeString cASNameRideableDead;
/// AS name played while the rideable is drowning.
extern const sead::SafeString cASNameRideableDrown;
/// AS played while the rideable is swimming.
extern const sead::SafeString cASNameRideableSwim;
/// AS name played when the rideable has sprained a leg in gear 1.
extern const sead::SafeString cASNameRideableSprainGear1;
/// AS name played while the rideable is waiting.
extern const sead::SafeString cASNameRideableWait;
/// AS name played while the rideable is waiting for a light.
extern const sead::SafeString cASNameRideableWaitLight;
/// AS name played while the rideable searches for something to look at.
extern const sead::SafeString cASNameRideableWaitSearch;

/// AS names of the gear animations, indexed by animal move type and gear.
extern sead::FixedSafeString<32> sAnimalGearASNames[6][5];

/// The frame ranges of the gear animations in which the gear may be switched.
extern const GearASFrameRange cGearSwitchFrameRanges[2];

/// Returns the priority with which the AS request @a name is applied, the higher the stronger.
s32 getRideableASRequestPriority(const sead::SafeString& name);

}  // namespace uking::act
