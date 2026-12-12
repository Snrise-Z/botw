#include "Game/Actor/actDragonChallengeMgr.h"

#include <prim/seadSafeString.h>
#include <prim/seadScopedLock.h>

#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::act {

// NON_MATCHING: the original compiler emits a redundant load of the atomic active count before
// destroying the members; our compiler drops it. Register allocation also differs.
DragonChallengeMgr::~DragonChallengeMgr() = default;

// NON_MATCHING: createInstance's inlined constructor emits the member zero-initialisation with a
// different grouping and instruction order; the initialisation itself is identical.
SEAD_SINGLETON_DISPOSER_IMPL(DragonChallengeMgr)

void DragonChallengeMgr::clearDropWait() {
    auto lock = sead::makeScopedLock(mCS);
    mDropWaitTimer.rate = 0.0f;
}

s32 DragonChallengeMgr::incrementActiveCount() {
    return mActiveCount.increment();
}

s32 DragonChallengeMgr::decRefAndFadeHornXLinks() {
    const s32 prev = mActiveCount.decrement();
    if (prev == 1) {
        auto lock = sead::makeScopedLock(mCS);
        mEffects[0].fadeXLink();
        mEffects[1].fadeXLink();
        mEffects[2].fadeXLink();
    }
    return prev;
}

void DragonChallengeMgr::emitHornXLink(s32 idx) {
    auto lock = sead::makeScopedLock(mCS);

    if (!mActor)
        return;
    if (!mProcLink.hasProc() || mActiveCount == 0)
        return;
    if (!mProcLink.hasProc() || static_cast<u32>(idx) > 2)
        return;

    idx = static_cast<u32>(idx) < 3 ? idx : 0;

    sead::SafeString names[3] = {
        "DLC2_DragonHorn_Blue",
        "DLC2_DragonHorn_Failure",
        "DLC2_DragonHorn_Orange",
    };
    ksys::xlink::xlinkSearchAndEmit(mActor, names[idx].cstr(), 2, &mEffects[idx]);
}

void DragonChallengeMgr::emitXLink(s32 idx) {
    emitHornXLink(idx);

    auto lock = sead::makeScopedLock(mCS);

    if (!mProcLink.hasProc() || mActiveCount == 0)
        return;
    if (!mProcLink.hasProc() || static_cast<u32>(idx) > 2)
        return;

    idx = static_cast<u32>(idx) < 3 ? idx : 0;
    if (mEffects[idx].isValid())
        mEffects[idx].setMtx(mMtx);
}

// NON_MATCHING: only register allocation and stack frame layout differ; the inlined
// HandleELink/HandleSLink fade/kill logic is identical.
void DragonChallengeMgr::fadeOrKillXLink(s32 idx, bool fade) {
    auto lock = sead::makeScopedLock(mCS);

    if (!mProcLink.hasProc() || mActiveCount == 0)
        return;
    if (!mProcLink.hasProc() || static_cast<u32>(idx) > 2)
        return;

    idx = static_cast<u32>(idx) < 3 ? idx : 0;
    eft::Effect& effect = mEffects[idx];

    {
        xlink2::HandleELink& handle = effect.mELink;
        auto* event = handle.getEvent();
        if (event != nullptr && event->getCreateId() == u32(handle.getCreateId())) {
            auto* user = event->getUserInstance();
            if (fade) {
                user->checkAndErrorCallInCalc(
                    "HandleELink::fade(%s)",
                    xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
                user->printLogFadeOrKill(
                    event, "HandleELink::fade(%s)",
                    xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
                handle.getEvent()->fade(-1);
            } else {
                user->checkAndErrorCallInCalc(
                    "HandleELink::kill(%s)",
                    xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
                user->printLogFadeOrKill(
                    event, "HandleELink::kill(%s)",
                    xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
                handle.getEvent()->kill();
            }
        }
    }

    {
        xlink2::HandleSLink& handle = effect.mSLink;
        auto* event = handle.getEvent();
        if (event != nullptr && event->getCreateId() == u32(handle.getCreateId())) {
            auto* user = event->getUserInstance();
            user->checkAndErrorCallInCalc(
                "HandleSLink::fade(%s)",
                xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
            user->printLogFadeOrKill(
                event, "HandleSLink::fade(%s)",
                xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
            handle.getEvent()->fade(-1);
        }
    }
}

void DragonChallengeMgr::updateEffectsMtx(const sead::Matrix34f& mtx) {
    auto lock = sead::makeScopedLock(mCS);

    if (!mProcLink.hasProc())
        return;

    {
        auto effect_lock = sead::makeScopedLock(mCS);
        if (mProcLink.hasProc() && mActiveCount != 0 && mProcLink.hasProc()) {
            if (mEffects[0].isValid())
                mEffects[0].setMtx(mtx);
        }
    }

    {
        auto effect_lock = sead::makeScopedLock(mCS);
        if (mProcLink.hasProc() && mActiveCount != 0 && mProcLink.hasProc()) {
            if (mEffects[1].isValid())
                mEffects[1].setMtx(mtx);
        }
    }

    {
        auto effect_lock = sead::makeScopedLock(mCS);
        if (mProcLink.hasProc() && mActiveCount != 0 && mProcLink.hasProc()) {
            if (mEffects[2].isValid())
                mEffects[2].setMtx(mtx);
        }
    }

    mMtx = mtx;
}

void DragonChallengeMgr::setStateFlag(u32 bit, bool on) {
    auto lock = sead::makeScopedLock(mCS);
    if (bit > 4)
        return;

    const u32 mask = 1u << bit;
    if (on)
        mStateFlags |= mask;
    else
        mStateFlags &= ~mask;
}

void DragonChallengeMgr::setAllStateFlags(bool on) {
    mStateFlags = on ? -1 : 0;
}

void DragonChallengeMgr::setStateFlagBit(u32 bit) {
    auto lock = sead::makeScopedLock(mCS);
    if (bit > 4)
        return;

    mStateFlags |= 1u << bit;
}

void DragonChallengeMgr::clearStateFlag(u32 bit) {
    auto lock = sead::makeScopedLock(mCS);
    if (bit > 4)
        return;

    mStateFlags &= ~(1u << bit);
}

// NON_MATCHING: only register allocation differs (the mStateFlags/mask operands are swapped).
bool DragonChallengeMgr::testStateFlag(u32 bit) {
    auto lock = sead::makeScopedLock(mCS);
    if (bit > 4)
        return false;

    return (mStateFlags & (1u << bit)) != 0;
}

bool DragonChallengeMgr::isDropWaitActive() {
    auto lock = sead::makeScopedLock(mCS);
    return mDropWaitTimer.rate == -1.0f;
}

void DragonChallengeMgr::startDropWaitTimer(f32 value) {
    auto lock = sead::makeScopedLock(mCS);
    mDropWaitTimer.value = value;
    mDropWaitTimer.previous_value = value;
    mDropWaitTimer.rate = -1.0f;
}

bool DragonChallengeMgr::updateDropWaitTimer() {
    auto lock = sead::makeScopedLock(mCS);
    mDropWaitTimer.update();
    return mDropWaitTimer.value <= 1.1920929e-07f;
}

}  // namespace uking::act
