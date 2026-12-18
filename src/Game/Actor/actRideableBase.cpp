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

}  // namespace uking::act
