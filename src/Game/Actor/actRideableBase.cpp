#include "Game/Actor/actRideableBase.h"

#include <prim/seadSafeString.h>
#include "Game/Actor/Horse/actHorseJumpChecker.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

namespace {

/// Whether the frame @a frame lies in the range that starts at @a start and ends at @a end. A
/// range whose start is after its end wraps around.
bool isInFrameRange(f32 frame, f32 start, f32 end) {
    if (start <= end)
        return start <= frame && frame <= end;

    return frame >= start || frame <= end;
}

}  // namespace

// NON_MATCHING: The original selects the timer and reason by address and shares one comparison.
// This build emits a separate compare and update for each gear.
void RideableBase::requestGearLimit(s32 gear, f32 frames, u32 reason) {
    const auto extend = [frames, reason](f32& timer, u32& active_reason) {
        if (timer < frames) {
            timer = frames;
            active_reason = reason;
        }
    };

    if (gear == 1)
        extend(mGear1LimitTimer, mGear1LimitReason);
    else if (gear == 2)
        extend(mGear2LimitTimer, mGear2LimitReason);
}

// NON_MATCHING: This build folds each reason's address calculation into the load.
u32 RideableBase::getGearLimitReason() const {
    if (mGear1LimitTimer > 0.0f)
        return mGear1LimitReason;
    if (mGear2LimitTimer > 0.0f)
        return mGear2LimitReason;
    return 0;
}

// NON_MATCHING: The original spills both gears to the stack. This build keeps them in registers
// and tests the current gear before the request when checking the transition to gear 4.
s32 RideableBase::calcAllowedGear(s32 gear) const {
    const s32 current = mASController.getRequestedOrCurrentGear();
    if (mASController.isChangingGear())
        return current;
    if (gear == 0)
        return 0;
    if (gear < current)
        return current - 1;
    if (gear == 4 && current < 3)
        return 3;
    return gear;
}

void RideableBase::ASController::setGearSlotWeight(s32 seq_idx, f32 weight) {
    ksys::as::ASList* as_list = mASList;
    as_list->setSequenceWeight(0, seq_idx, weight);
    if (mASRequestFlags & 0x40)
        as_list->setSequenceWeight(1, seq_idx, weight);
}

void RideableBase::ASController::requestASForce() {
    mASRequestFlags |= 0x20;
}

s32 RideableBase::ASController::getPlayingGearSlotMaybe() {
    if ((mASRequestFlags & 0x2) != 0)
        return 0;

    if (mASList->invokeSequenceFunction(0, 0, &ksys::as::Sequence::hasAnim))
        return 0;

    if (!mASList->invokeSequenceFunction(0, mGearSlot, &ksys::as::Sequence::hasAnim))
        return 0;

    return mGearSlot;
}

RideableBase::ASController::ASController()
    : mASList(nullptr), mGearType(0), mCurrentGear(0), mRequestedGearType(0), mRequestedGear(0),
      mGearTransitionTimer(0.0f), mGearTransitionDuration(0.0f), mJumpChecker(nullptr),
      mGearTopTimer(-1.0f), mGearTopTimerRate(1.0f), mGearTopJumpParam(0.0f), mGearTopASState(0),
      mSubSlotState(0), mGearSlot(1), mGearAtASRequest(3), mCurrentASSlot(0), mPendingASSlot(0),
      mASRequestFlags(2) {}

// NON_MATCHING: the sub-sequence-set flag is cleared with a mask constant that the original loads
// into a temporary while this build embeds it in the bitwise operation; the control flow and the
// resulting flags are the same.
void RideableBase::ASController::init(ksys::as::ASList* as_list) {
    mASList = as_list;

    if (as_list->getNumSequences(0) >= 3 && as_list->getNumSequences(1) == 3)
        mASRequestFlags |= 0x40;
    else
        mASRequestFlags &= ~u16(0x40);

    mSlotASNames[0] = sead::SafeString::cEmptyString;
    mSlotASNames[1] = sead::SafeString::cEmptyString;
    mSlotASNames[2] = sead::SafeString::cEmptyString;
}

// NON_MATCHING: register allocation only; the original caches the AS request flags across the
// inlined setGearSlotWeight call and keeps the AS list and the gear slot in different registers
// than this build. The calls and values are identical.
void RideableBase::ASController::reset(bool clearRequestedGear, bool immediate) {
    resetSlot(0, 1, immediate);
    resetSlot(0, 2, immediate);

    mGearType = 0;
    mCurrentGear = 0;
    if (clearRequestedGear) {
        mRequestedGearType = 0;
        mRequestedGear = 0;
    }

    mGearTopTimer = -1.0f;
    mGearTopTimerRate = 1.0f;
    mJumpChecker = nullptr;
    mGearTopJumpParam = 0.0f;
    mGearTopASState = 0;

    if (mSubSlotState == 2) {
        setGearSlotWeight(mGearSlot, 1.0f);
        mSubSlotState = 0;
    }
}

void RideableBase::ASController::resetSlot(s32 seq_set, s32 seq_idx, bool immediate) {
    if (mASList->invokeSequenceFunction(seq_set, seq_idx, &ksys::as::Sequence::hasAnim))
        mASList->resetSequence(seq_set, seq_idx, immediate);

    if (seq_set != 0)
        return;
    if ((mASRequestFlags & 0x40) == 0)
        return;

    if ((mASRequestFlags & 0x80) == 0) {
        const sead::SafeString& cur_name = mASList->getCurrentASName(1, seq_idx);
        if (!cur_name.isEmpty() && cur_name != mSlotASNames[seq_idx])
            return;
    }

    if (mASList->invokeSequenceFunction(1, seq_idx, &ksys::as::Sequence::hasAnim))
        mASList->resetSequence(1, seq_idx, immediate);
    mSlotASNames[seq_idx] = sead::SafeString::cEmptyString;
}

void RideableBase::ASController::resetSlotImmediate(s32 seq_set, s32 seq_idx) {
    if (mASList->invokeSequenceFunction(seq_set, seq_idx, &ksys::as::Sequence::hasAnim))
        mASList->resetSequence(seq_set, seq_idx, true);

    if (seq_set != 0)
        return;
    if ((mASRequestFlags & 0x40) == 0)
        return;

    if ((mASRequestFlags & 0x80) == 0) {
        const sead::SafeString& cur_name = mASList->getCurrentASName(1, seq_idx);
        if (!cur_name.isEmpty() && cur_name != mSlotASNames[seq_idx])
            return;
    }

    if (mASList->invokeSequenceFunction(1, seq_idx, &ksys::as::Sequence::hasAnim))
        mASList->resetSequence(1, seq_idx, true);
    mSlotASNames[seq_idx] = sead::SafeString::cEmptyString;
}

void RideableBase::ASController::playASOnSlot(const sead::SafeString& name, s32 slot,
                                              s32 hybrid_slot, s32 seq_bank, s32 seq_bank2) {
    if (mASList->getCurrentASName(hybrid_slot, seq_bank2).isEmpty() ||
        (slot == hybrid_slot && seq_bank == seq_bank2)) {
        setASOnSlot(name, slot, seq_bank);
        return;
    }

    mASList->playAS(name, slot, hybrid_slot, seq_bank, seq_bank2);

    if ((slot | hybrid_slot) != 0)
        return;
    if ((mASRequestFlags & 0x40) == 0)
        return;

    if ((mASRequestFlags & 0x80) == 0) {
        const sead::SafeString& cur_name = mASList->getCurrentASName(1, seq_bank);
        if (!cur_name.isEmpty() && cur_name != mSlotASNames[seq_bank])
            return;
    }

    mASList->playAS(name, 1, 1, seq_bank, seq_bank2);
    mASList->linkSequences(1, 0, seq_bank, seq_bank);
    mSlotASNames[seq_bank] = name;
}

void RideableBase::ASController::setASOnSlot(const sead::SafeString& name, s32 seq_set, s32 slot) {
    mASList->startAnimationMaybe(-1.0f, -1.0f, name, seq_set, slot, true);

    if (seq_set != 0)
        return;
    if ((mASRequestFlags & 0x40) == 0)
        return;

    if ((mASRequestFlags & 0x80) == 0) {
        const sead::SafeString& cur_name = mASList->getCurrentASName(1, slot);
        if (!cur_name.isEmpty() && cur_name != mSlotASNames[slot])
            return;
    }

    mASList->startAnimationMaybe(-1.0f, -1.0f, name, 1, slot, true);
    mASList->linkSequences(1, 0, slot, slot);
    mSlotASNames[slot] = name;
}

// NON_MATCHING: code generation only; the compiler lays the blocks out differently, negates the
// hasAnim test, and expresses the gear index clamps with different comparisons. The control flow
// and the computed values are the same.
void RideableBase::ASController::updateGearAS(f32 value) {
    if (mCurrentGear != mRequestedGear) {
        const s8 other_slot = 3 - mGearSlot;
        mCurrentGear = mRequestedGear;
        mGearSlot = other_slot;

        const s32 slot = mCurrentGear != 0 ? other_slot : getPlayingGearSlotMaybe();
        if (value >= 0.0f) {
            u8 gear_type = mGearType;
            if (gear_type >= 6)
                gear_type = 0;
            u8 gear = mCurrentGear;
            if (gear >= 5)
                gear = 0;

            const sead::SafeString& gear_as_name = sAnimalGearASNames[gear_type][gear];
            if (mASList->getCurrentASName(0, slot) != gear_as_name ||
                mASList->isASFinished(0, slot))
                setASOnSlot(gear_as_name, 0, slot);
            mASList->invokeSequenceFunction(0, slot, &ksys::as::Sequence::setModelEffectAmount,
                                            value);
        }

        if (slot != 0) {
            resetSlotImmediate(0, 0);
            resetSlotImmediate(0, 3 - slot);
        } else {
            resetSlotImmediate(0, 1);
            resetSlotImmediate(0, 2);
        }
    } else if (mCurrentGear == 0) {
        const s32 slot = getPlayingGearSlotMaybe();
        if (value >= 0.0f)
            mASList->invokeSequenceFunction(0, slot, &ksys::as::Sequence::setModelEffectAmount,
                                            value);
    } else if (value >= 0.0f) {
        mASList->invokeSequenceFunction(0, mGearSlot, &ksys::as::Sequence::setModelEffectAmount,
                                        value);
    }

    if (mSubSlotState == 2) {
        setGearSlotWeight(mGearSlot, 1.0f);
        mSubSlotState = 0;
    }
}

// NON_MATCHING: the original spills the requested gear type and gear to the stack and reloads them;
// this build spills them too only when they are held in volatile locals (register allocation),
// which also introduces a frame pointer and a non-tail call to resetSlotImmediate. The control
// flow, the calls and the resulting state are identical.
void RideableBase::ASController::requestGearAS(u32 gear_type, s32 gear, f32 transitionDuration) {
    volatile u32 new_gear_type = gear_type;
    volatile s32 new_gear = gear;

    if ((mCurrentGear != mRequestedGear || mGearType != mRequestedGearType) &&
        mGearTransitionTimer > 0.0f)
        return;

    if (mGearType == gear_type && mRequestedGear == gear)
        return;

    mRequestedGearType = new_gear_type;
    mRequestedGear = new_gear;

    if (mGearType == mRequestedGearType && mCurrentGear == mRequestedGear) {
        resetSlotImmediate(0, 3 - mGearSlot);
        return;
    }

    mGearTransitionDuration = transitionDuration;
    mGearTransitionTimer = 0.0f;
}

bool RideableBase::ASController::requestJump(HorseJumpChecker* checker, f32 gearTopTimerRate,
                                             f32 gearTopTimer, f32 gearTopJumpParam, bool* out) {
    const f32 ramp_frames = checker->mGearTopRampFrames;
    if (ramp_frames > gearTopTimer && mGearTopASState == 0)
        return false;

    if (mGearTopASState == 2 && mJumpChecker != checker)
        return false;

    if (mGearTopASState > 2)
        return false;

    mJumpChecker = checker;
    mGearTopTimer = gearTopTimer;
    mGearTopTimerRate = gearTopTimerRate;
    mGearTopJumpParam = gearTopJumpParam;

    if (mGearTopASState == 2)
        *out = gearTopTimer / ramp_frames > 0.5f;
    else
        *out = true;

    return true;
}

void RideableBase::ASController::clearJump() {
    mJumpChecker = nullptr;
    mGearTopTimer = -1.0f;
    mGearTopTimerRate = 1.0f;
    mGearTopJumpParam = 0.0f;
    mGearTopASState = 0;
}

// NON_MATCHING: code generation only; this build narrows the gear slot with a sign-extending load
// while the original zero-extends it, and schedules the frame reads and range comparisons
// differently. The behaviour is identical for the gear slots that occur here.
bool RideableBase::ASController::isInJumpFrameRange(f32 margin, HorseJumpChecker* checker) {
    if (mGearTopASState != 2)
        return false;
    if (mJumpChecker != checker)
        return false;
    if (!checker)
        return false;

    f32 range[2];
    checker->getJumpFrameRange(range, mCurrentGear);
    range[0] -= margin;
    range[1] += margin;

    const s32 slot = 3 - mGearSlot;
    const f32 start_frame = mASList->getSequenceValue(0, slot, &ksys::as::getSlotStartFrame, 0);
    const f32 frame = mASList->getSequenceValue(0, slot, &ksys::as::getSlotFrame, 0);
    if (range[0] <= frame && frame <= range[1])
        return true;

    if (start_frame >= range[0])
        return false;

    return mASList->isFrameInRange(0, slot, range[1]);
}

f32 RideableBase::ASController::getGearSlotFrame() {
    if (!mASList->isASFinished(0, 0))
        return 0.0f;

    return mASList->getSequenceValue(0, mGearSlot, &ksys::as::getSlotFrame, 0);
}

f32 RideableBase::ASController::getGearSlotEndFrame() {
    if (!mASList->isASFinished(0, 0))
        return 0.0f;

    return mASList->getSequenceValue(0, mGearSlot, &ksys::as::getSlotEndFrame, 0);
}

f32 RideableBase::ASController::getGearSlotFrameRate() {
    if (!mASList->isASFinished(0, 0))
        return 1.0f;

    return mASList->getSequenceValue(0, mGearSlot, &ksys::as::getSlotFrameRate, 0);
}

// NON_MATCHING: code generation only; the AS name comparisons use different registers and the flag
// update is emitted as a conditional select instead of a branch over the clear, with the pending
// priority sign-extended in a different register. The control flow, the calls and the resulting
// state are identical.
bool RideableBase::ASController::requestAS(const sead::SafeString& name, bool flag) {
    const bool is_gear_top = name == cASNameRideableCourbette;

    if (name == cASNameRideableWait) {
        clearRequestedAS(false);
        return true;
    }

    if (is_gear_top && mCurrentGear < 3)
        return false;

    const s8 priority = getRideableASRequestPriority(name);
    if (priority >= mPendingASSlot) {
        mPendingASName = name;
        mPendingASSlot = priority;
        if (is_gear_top)
            mGearAtASRequest = mCurrentGear;
    }

    if (flag)
        mASRequestFlags |= 0x200;
    else
        mASRequestFlags &= ~0x200;

    return true;
}

void RideableBase::ASController::clearRequestedAS(bool force) {
    if ((mASRequestFlags & 0x400) != 0 && !force)
        return;

    mASRequestFlags &= ~0x610;
    mASRequestFlags |= 0x10;
    if (!mPendingASName.isEmpty()) {
        mPendingASName = sead::SafeString::cEmptyString;
        mPendingASSlot = 0;
    }
}

// NON_MATCHING: the control flow, calls and computed values match the original; the remaining
// differences are code generation only: the inlined getPlayingGearSlotMaybe, the addressing of
// cGearSwitchFrameRanges, and register allocation.
void RideableBase::ASController::update(f32 frameScale, f32 gearRate, bool useGearTop,
                                        bool resetGearSlot) {
    // The AS that is playing on each of the three gear slots.
    sead::SafeString as_names[3] = {mASList->getCurrentASName(0, 0),
                                    mASList->getCurrentASName(0, 1),
                                    mASList->getCurrentASName(0, 2)};

    if ((mASRequestFlags & 0x8) != 0) {
        syncSubSlotAS();
        return;
    }

    if (as_names[0] == cASNameRideableDead || as_names[0] == cASNameRideableDrown) {
        reset(true, true);
        syncSubSlotAS();
        return;
    }

    // Whether an AS request is waiting to be played.
    bool requested = false;
    if (!mASList->invokeSequenceFunction(0, 0, &ksys::as::Sequence::isPlaying))
        requested = (mASRequestFlags >> 4) & 1;
    const bool playing = mASList->invokeSequenceFunction(0, 0, &ksys::as::Sequence::isPlaying);
    const u16 flags_before = mASRequestFlags;
    mASRequestFlags &= ~0x30;

    if (mASList->isASFinished(0, 0)) {
        requested = false;
        if (mASList->invokeSequenceFunction(0, 0, &ksys::as::Sequence::hasAnim)) {
            const bool had_flag = (flags_before & 0x4) != 0;
            mASRequestFlags |= 0x4;
            if (!had_flag) {
                syncSubSlotAS();
                return;
            }
        } else {
            mASRequestFlags |= 0x4;
        }
    } else {
        mASRequestFlags &= ~0x4;

        if (as_names[0] == cASNameRideableSprainGear1) {
            requested = true;
        } else {
            // Whether the gear-top jump was requested while the AS was not playing yet.
            const bool gear_top_requested = (playing ^ 1) & ((flags_before & 0x20) >> 5);

            if (as_names[0] == cASNameRideableWait) {
                mGearType = 0;
                mCurrentGear = 0;
                resetSlotImmediate(0, 1);
                resetSlotImmediate(0, 2);
                requested = false;
            } else if (as_names[0] == cASNameRideableWaitLight && mPendingASName.isEmpty()) {
                mGearType = 0;
                mCurrentGear = 0;
                resetSlotImmediate(0, 1);
                resetSlotImmediate(0, 2);
                requested = false;
                if (mRequestedGear != 0) {
                    // fall through to the gear AS below
                } else {
                    syncSubSlotAS();
                    return;
                }
            } else if (mCurrentASName.isEmpty() || as_names[0] != mCurrentASName) {
                // The requested AS has not been played yet: either drop everything or, if the AS
                // is still playing, keep the request for the next update.
                const bool keep_request = requested || gear_top_requested;
                const bool still_playing =
                    mASList->invokeSequenceFunction(0, 0, &ksys::as::Sequence::isPlaying);
                reset(!keep_request, !still_playing);
                mCurrentASName = sead::SafeString::cEmptyString;
                mCurrentASSlot = 0;
                mPendingASName = sead::SafeString::cEmptyString;
                mPendingASSlot = 0;
                requested = false;
                if (!keep_request) {
                    syncSubSlotAS();
                    return;
                }
            } else if (!mPendingASName.isEmpty() && mPendingASSlot >= mCurrentASSlot) {
                // Play the pending AS on the slot it asked for.
                const s32 slot = mCurrentGear != 0 ? mGearSlot : getPlayingGearSlotMaybe();
                playASOnSlot(mPendingASName, 0, 0, 0, slot);
                reset(true, false);
                mCurrentASName = mPendingASName;
                mCurrentASSlot = mPendingASSlot;
                mPendingASName = sead::SafeString::cEmptyString;
                mPendingASSlot = 0;
                syncSubSlotAS();
                return;
            } else {
                if (requested) {
                    requested = false;
                } else {
                    syncSubSlotAS();
                    return;
                }
            }
        }
    }

    // ---- Gear AS handling ----
    if (!mPendingASName.isEmpty()) {
        // The AS that is pending was requested while the gear animations were running.
        const s32 slot = mCurrentGear != 0 ? mGearSlot : getPlayingGearSlotMaybe();
        playASOnSlot(mPendingASName, 0, 0, 0, slot);
        reset(true, false);
        mCurrentASName = mPendingASName;
        mCurrentASSlot = mPendingASSlot;
        mPendingASName = sead::SafeString::cEmptyString;
        // The request is dropped once it has been played; if it was flagged as a temporary one the
        // flag is downgraded.
        if ((mASRequestFlags & 0x200) != 0)
            mASRequestFlags |= 0x400;
        else
            mASRequestFlags &= ~0x400;
        mASRequestFlags &= ~0x200;
        mPendingASSlot = 0;
        syncSubSlotAS();
        return;
    }

    mCurrentASName = sead::SafeString::cEmptyString;
    mCurrentASSlot = 0;

    // While the gear-top ramp is running the jump AS is blended into the gear animation.
    if (mGearTopASState >= 2 && mGearTopASState <= 4 && mGearTopTimer >= 0.0f && mJumpChecker) {
        updateGearAS(mGearTopTimerRate * gearRate);
        resetSlotImmediate(0, 0);

        const f32 ramp_frames = mJumpChecker->mGearTopRampFrames;
        if (mGearTopTimer >= ramp_frames) {
            // The ramp has ended: the gear AS takes over again.
            resetSlotImmediate(0, 3 - mGearSlot);
            setGearSlotWeight(mGearSlot, 1.0f);
            mGearTopASState = 1;
            mGearTopTimer = -1.0f;
            syncSubSlotAS();
            return;
        }

        const f32 jump_frame = mJumpChecker->mJumpStartFrame;
        const sead::SafeString& jump_as_name = mJumpChecker->getJumpASName(mCurrentGear);
        if (as_names[3 - mGearSlot] != jump_as_name) {
            mASList->setObjectStateFlag(0x42, 0x13, mGearTopJumpParam > 0.5f, 0);
            if (mGearTopJumpParam > 0.5f)
                mASRequestFlags |= 0x100;
            else
                mASRequestFlags &= ~0x100;
            setASOnSlot(jump_as_name, 0, 3 - mGearSlot);
        }

        mASList->setSequenceValue(
            0, 3 - mGearSlot,
            (jump_frame - mGearTopTimer) /
                mASList->getSequenceValue(0, 3 - mGearSlot, ksys::as::getSlotFrame, 0));
        const f32 ratio = mGearTopTimer / ramp_frames;
        setGearSlotWeight(mGearSlot, ratio);
        setGearSlotWeight(3 - mGearSlot, 1.0f - ratio);
        mGearTopASState = 2;
        mGearTopTimer = -1.0f;
        syncSubSlotAS();
        return;
    }

    mGearTopTimer = -1.0f;
    mGearTopTimerRate = 1.0f;

    if (mGearTopASState >= 2 && mGearTopASState <= 4) {
        if (!useGearTop || !mJumpChecker) {
            // The gear-top jump cannot be started: a running ramp that has already played the jump
            // AS waits for the animation to finish, otherwise the ramp is dropped.
            mGearTopASState = mGearTopASState > 2 ? 5 : 0;
            mJumpChecker = nullptr;
        } else {
            // Start the gear-top ramp: the jump AS is played on the other gear slot.
            updateGearAS(-1.0f);
            resetSlotImmediate(0, 0);

            if (mGearTopASState < 3) {
                mASList->setObjectStateFlag(0x42, 0x13, mGearTopJumpParam > 0.5f, 0);
                const s8 old_slot = mGearSlot;
                mGearSlot = 3 - old_slot;
                resetSlot(0, old_slot, false);
                setGearSlotWeight(mGearSlot, 1.0f);
                mGearTopASState = 3;
            }

            const sead::SafeString& jump_as_name = mJumpChecker->getJumpASName(mCurrentGear);
            if (as_names[mGearSlot] != jump_as_name) {
                setASOnSlot(jump_as_name, 0, mGearSlot);
                mASList->setSequenceValue(
                    0, mGearSlot,
                    mJumpChecker->mJumpStartFrame /
                        mASList->getSequenceValue(0, mGearSlot, ksys::as::getSlotFrame, 0));
            }

            if (mGearTopASState == 4 ||
                mASList->invokeSequenceCallback(0x37, nullptr, 0, mGearSlot,
                                                &ksys::as::isEntryState, 0, true)) {
                mASList->invokeSequenceFunction(0, mGearSlot,
                                                &ksys::as::Sequence::setModelEffectAmount, 0.0f);
                mGearTopASState = 4;
                syncSubSlotAS();
                return;
            }

            // The jump AS is still active: drive the model effect from the jump arc.
            const HorseJumpChecker* checker = mJumpChecker;
            const f32 end_frame =
                mASList->getSequenceValue(0, mGearSlot, ksys::as::getSlotEndFrame, 0);
            const f32 jump_duration =
                checker->mJumpSpeed / (checker->mJumpArcScale * checker->mJumpArcRate);
            mASList->invokeSequenceFunction(0, mGearSlot, &ksys::as::Sequence::setModelEffectAmount,
                                            ((checker->mJumpAnimDuration / 30.0f) / end_frame) /
                                                jump_duration);
            syncSubSlotAS();
            return;
        }
    }

    if (mGearTopASState == 5) {
        if (!mASList->isASFinished(0, mGearSlot)) {
            mASList->invokeSequenceFunction(0, mGearSlot, &ksys::as::Sequence::setModelEffectAmount,
                                            frameScale * gearRate);
            syncSubSlotAS();
            return;
        }

        mASList->setObjectValue(1, 0, 0.0f);
        mASList->setObjectValue(9, 0, 0.0f);
    }

    mGearTopASState = 0;

    // The slot whose animation the gear AS is blended with.
    const s32 blend_slot = mCurrentGear != 0 ? mGearSlot : getPlayingGearSlotMaybe();

    // ---- Gear change ----
    if (mGearType != mRequestedGearType) {
        mGearType = mRequestedGearType;
        mCurrentGear = mRequestedGear;
        resetSlotImmediate(0, 3 - mGearSlot);
    } else if (mCurrentGear != mRequestedGear) {
        if (mRequestedGear != 0) {
            if (mCurrentGear == 0) {
                mCurrentGear = mRequestedGear;
                resetSlotImmediate(0, 3 - mGearSlot);
            }
        } else if ((mASRequestFlags & 0x1) == 0) {
            mCurrentGear = 0;
            resetSlotImmediate(0, 3 - mGearSlot);
        }
    } else if (resetGearSlot) {
        resetSlotImmediate(0, mGearSlot);
        resetSlotImmediate(0, 3 - mGearSlot);
    }

    if (mCurrentGear != mRequestedGear) {
        if (mRequestedGear == 0) {
            // While the gear is being released the gear is only switched while the animation is
            // inside one of the frame ranges in which a gear change is allowed.
            const f32 frame_rate =
                mASList->getSequenceValue(0, mGearSlot, ksys::as::getSlotFrameRate, 0);
            const GearASFrameRange& range = cGearSwitchFrameRanges[0];
            if (isInFrameRange(frame_rate, range.mStart, range.mEnd) ||
                isInFrameRange(frame_rate, cGearSwitchFrameRanges[1].mStart,
                               cGearSwitchFrameRanges[1].mEnd)) {
                mCurrentGear = mRequestedGear;
            }
        } else {
            const f32 transition = mGearTransitionTimer / mGearTransitionDuration;

            if (transition >= 1.0f) {
                // The blend between the two gears has ended.
                resetSlot(0, mGearSlot, false);
                const s8 old_slot = mGearSlot;
                mGearSlot = 3 - old_slot;
                setGearSlotWeight(mGearSlot, 1.0f);
                mCurrentGear = mRequestedGear;
                ksys::Timer::update(&mGearTransitionTimer, 1.0f);
                mSubSlotState = 0;
                syncSubSlotAS();
                return;
            }

            const s8 old_slot = mGearSlot;
            const s8 new_slot = 3 - old_slot;
            if (transition <= 0.0f) {
                // Start the blend between the two gears.
                u8 gear_type = mGearType;
                if (gear_type >= 6)
                    gear_type = 0;
                u8 gear = mRequestedGear;
                if (gear >= 5)
                    gear = 0;
                playASOnSlot(sAnimalGearASNames[gear_type][gear], 0, 0, new_slot, blend_slot);
            }

            // Blend the frame value of the new gear animation into the old one.
            const f32 old_rate =
                mASList->getSequenceValue(0, new_slot, ksys::as::getSlotEndFrame, 0);
            const f32 new_rate =
                mASList->getSequenceValue(0, old_slot, ksys::as::getSlotEndFrame, 0);
            f32 blend = 1.0f;
            if (new_rate != 0.0f)
                blend = transition * (old_rate / new_rate - 1.0f) + 1.0f;
            mASList->invokeSequenceFunction(0, old_slot, &ksys::as::Sequence::setModelEffectAmount,
                                            frameScale * gearRate * blend);

            setGearSlotWeight(old_slot, 1.0f - transition);
            setGearSlotWeight(new_slot, transition);

            // The blend runs from the start of the old gear animation to the end of the new one.
            const f32 frame_rate =
                mASList->getSequenceValue(0, old_slot, ksys::as::getSlotFrameRate, 0);
            const f32 frame = mASList->getSequenceValue(0, old_slot, ksys::as::getSlotFrame, 0);
            f32 ratio = frame != 0.0f ? frame_rate / frame : 0.0f;
            if (mCurrentGear == 3) {
                if (mRequestedGear == 2)
                    ratio *= 0.5f;
            } else if (mCurrentGear == 2 && mRequestedGear == 3) {
                if (ratio < 0.5f)
                    ratio += ratio;
                else
                    ratio = ratio + ratio - 1.0f;
            }
            mASList->setSequenceValue(0, new_slot, ratio);

            ksys::Timer::update(&mGearTransitionTimer, 1.0f);
            mSubSlotState = 0;
            syncSubSlotAS();
            return;
        }
    }

    if (mCurrentGear == 0 && (mASRequestFlags & 0x2) == 0) {
        syncSubSlotAS();
        return;
    }

    // ---- Play the animation of the current gear ----
    const s32 slot = mCurrentGear != 0 ? mGearSlot : getPlayingGearSlotMaybe();

    u8 gear_type = mGearType;
    if (gear_type >= 6)
        gear_type = 0;
    u8 gear = mCurrentGear;
    if (gear >= 5)
        gear = 0;
    const sead::SafeString& gear_as_name = sAnimalGearASNames[gear_type][gear];

    if (as_names[slot] != gear_as_name || mASList->isASFinished(0, slot))
        playASOnSlot(gear_as_name, 0, 0, slot, blend_slot);

    mASList->invokeSequenceFunction(0, slot, &ksys::as::Sequence::setModelEffectAmount,
                                    frameScale * gearRate);

    if (slot != 0) {
        if (!(requested && mSubSlotState != 0))
            resetSlot(0, 0, blend_slot != 0);
        resetSlot(0, 3 - slot, blend_slot != 3 - slot);
    } else {
        resetSlot(0, 1, blend_slot != 1);
        resetSlot(0, 2, blend_slot != 2);
    }

    // ---- Sub slot animation ----
    switch (mSubSlotState) {
    case 2:
        if (as_names[0] == cASNameRideableSprainGear1) {
            if (mASList->isFrameInRange(0, 0, 2.0f) || mASList->isFrameInRange(0, 0, 14.0f)) {
                resetSlotImmediate(0, 0);
                setGearSlotWeight(mGearSlot, 1.0f);
                mSubSlotState = 0;
            } else {
                ksys::as::linkSequences(mASList, mASList, 0, 0, 0, mGearSlot);
            }
        } else {
            setGearSlotWeight(mGearSlot, 1.0f);
            mSubSlotState = 0;
        }
        break;
    case 1:
        if (as_names[0] == cASNameRideableSprainGear1) {
            mSubSlotState = 2;
            break;
        }
        if (!mASList->isFrameInRange(0, mGearSlot, 2.0f) &&
            !mASList->isFrameInRange(0, mGearSlot, 14.0f)) {
            setGearSlotWeight(mGearSlot, 1.0f);
            break;
        }
        // Blend the sprained gear animation into the gear slot.
        setASOnSlot(cASNameRideableSprainGear1, 0, 0);
        setGearSlotWeight(0, 1.0f);
        setGearSlotWeight(mGearSlot, 0.0f);
        ksys::as::linkSequences(mASList, mASList, 0, 0, 0, mGearSlot);
        mSubSlotState = 2;
        break;
    default:
        setGearSlotWeight(mGearSlot, 1.0f);
        break;
    }

    syncSubSlotAS();
}

void RideableBase::ASController::clearPendingASIfNamedMaybe(const char* name, va_list args) {
    if ((mASRequestFlags & 0x400) != 0)
        return;

    const sead::SafeString& current = mASList->getCurrentASName(0, 0);
    while (name != nullptr) {
        if (current == name)
            mASRequestFlags |= 0x10;
        if (mPendingASName == name) {
            mPendingASName = sead::SafeString::cEmptyString;
            mPendingASSlot = 0;
        }
        name = va_arg(args, const char*);
    }
}

// NON_MATCHING: code generation only; this build emits the block that turns "the current AS was
// found in the name list" into a return once for each of the two loop paths that reach it, while
// the original shares a single copy. The calls, the flags and the control flow are identical.
void RideableBase::ASController::cancelRequestedASByNames(const char* name, va_list args) {
    if ((mASRequestFlags & 0x400) != 0)
        return;

    const sead::SafeString& current = mASList->getCurrentASName(0, 0);
    if (name == nullptr) {
        mASRequestFlags |= 0x10;
        mPendingASName = sead::SafeString::cEmptyString;
        mPendingASSlot = 0;
        return;
    }

    // Whether the current AS and the pending AS have not been found in the name list yet.
    bool current_not_listed = true;
    bool pending_not_listed = true;
    do {
        if (current_not_listed && current == name)
            current_not_listed = false;
        if (pending_not_listed) {
            if (mPendingASName == name) {
                // Once the pending AS has been found too the request is kept as is.
                if (!current_not_listed)
                    return;
                pending_not_listed = false;
            }
        } else if (!current_not_listed) {
            return;
        }
        name = va_arg(args, const char*);
    } while (name != nullptr);

    if (current_not_listed)
        mASRequestFlags |= 0x10;
    if (pending_not_listed) {
        mPendingASName = sead::SafeString::cEmptyString;
        mPendingASSlot = 0;
    }
}

bool RideableBase::ASController::isRequestedASAnyOf(const char* name, va_list args) {
    while (name != nullptr) {
        if (mPendingASName == name)
            return true;
        name = va_arg(args, const char*);
    }
    return false;
}

void RideableBase::ASController::requestSubSlotResync() {
    mASRequestFlags |= 0x80;
}

// NON_MATCHING: code generation only; this build zero-extends the 16-bit AS request flags with a
// redundant mask before testing the sub-slot resync bit. The flags, the calls and the control flow
// are identical.
void RideableBase::ASController::syncSubSlotAS() {
    if ((mASRequestFlags & 0x40) == 0)
        return;

    for (s32 i = 0; i < 3; ++i) {
        if ((mASRequestFlags & 0x40) == 0)
            continue;

        if ((mASRequestFlags & 0x80) == 0) {
            const sead::SafeString& cur_sub = mASList->getCurrentASName(1, i);
            if (!cur_sub.isEmpty() && cur_sub != mSlotASNames[i])
                continue;
        }

        const sead::SafeString& cur_sub = mASList->getCurrentASName(1, i);
        const sead::SafeString& cur_main = mASList->getCurrentASName(0, i);
        if (cur_main.isEmpty()) {
            if (mASList->invokeSequenceFunction(1, i, &ksys::as::Sequence::hasAnim))
                mASList->resetSequence(1, i, true);
            mSlotASNames[i] = sead::SafeString::cEmptyString;
            continue;
        }

        if (cur_sub == cur_main) {
            if ((mASRequestFlags & 0x80) == 0)
                continue;
        } else {
            mASList->startAnimationMaybe(-1.0f, -1.0f, cur_main, 1, i, true);
        }
        mASList->linkSequences(1, 0, i, i);
        mSlotASNames[i] = cur_main;
    }

    mASRequestFlags &= ~0x80;
}

}  // namespace uking::act
