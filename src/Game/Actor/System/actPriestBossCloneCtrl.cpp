#include "Game/Actor/System/actPriestBossCloneCtrl.h"

#include "Game/Actor/System/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

namespace {
using UnitFlag = PriestBossMetaAIUnit::Flag;
}

PriestBossCloneCtrl::PriestBossCloneCtrl() = default;

PriestBossCloneCtrl::~PriestBossCloneCtrl() = default;

void PriestBossCloneCtrl::start(const StartArg& arg) {
    mUnit = arg.unit;
    mTimerDuration = arg.timerDuration;
    mSleepCount = arg.sleepCount;
    if (!mUnit || !arg.timerElapsed)
        return;

    mFlags.setBit(Flag(Flag::TimerDone));
    calc();
}

// NON_MATCHING: the entry-scan loop keeps its own counter in the original, while here the index is
// folded into the induction variable (the loop is rotated); the rest of the body is identical.
void PriestBossCloneCtrl::calc() {
    if (!mUnit)
        return;

    if (!mUnit->mFlags.isOnBit(UnitFlag(UnitFlag::IsClonesSpawned)))
        mUnit->resetEntryState();

    if (mState == 1) {
        s32 sleepCount = 0;
#pragma clang loop unroll(disable)
        for (s32 i = 1; i < 9; ++i) {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (mUnit->acquireEntryActor(i + 2, &accessor) && accessor.isStateSleep()) {
                if (++sleepCount >= mSleepCount) {
                    mState = 2;
                    break;
                }
            }
        }
    }

    updateTimer();

    if (mState == 4) {
        while (!mRequests.empty()) {
            Request& request = mRequests.front();
            if (request.type == 3)
                warpSleepingEntryActorToLinkedActor(request);
            else if (request.type == 2)
                warpSleepingEntryActors(request);
            mRequests.popFront();
        }

        if (mPendingCount == 0)
            mState = 5;
    }

    resetWhenAllDone();
}

// NON_MATCHING: like calc(), the entry-scan loop is rotated and uses a strength-reduced index
// instead of a separate counter; the rest of the body is identical.
void PriestBossCloneCtrl::reset() {
    if (!mUnit)
        return;

    mFlags.resetBit(Flag(Flag::TimerDone));

    if (mUnit->mFlags.isOnBit(UnitFlag(UnitFlag::IsCloneDamaged))) {
        mFlags.setBit(Flag(Flag::TimerDone));
    } else {
#pragma clang loop unroll(disable)
        for (s32 i = 1; i < 9; ++i) {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (mUnit->acquireEntryActor(i + 2, &accessor) && accessor.isStateSleep()) {
                mFlags.setBit(Flag(Flag::TimerDone));
                break;
            }
        }
    }

    mState = 1;
    mTimer = 0;
    mRequests.clear();
    mPendingCount = 0;

    for (s32 i = 0; i < mPool.entries.size(); ++i)
        mPool.freeList.free(mPool.entries[i]);
    mPool.entries.clear();

    mUnit->mFlags.resetBit(UnitFlag(UnitFlag::IsCloneAttackEnabled));
    mUnit->mFlags.resetBit(UnitFlag(UnitFlag::IsClonesSpawned));
    mUnit->resetEntryState();
}

// NON_MATCHING: after forcing the timer to the duration the original still compares the two values,
// while here the redundant comparison is folded away.
void PriestBossCloneCtrl::updateTimer() {
    if (mState != 2)
        return;

    mTimer += ksys::VFR::instance()->getDeltaFrame();

    if (mFlags.isOnBit(Flag(Flag::TimerDone))) {
        mTimer = mTimerDuration;
        mFlags.resetBit(Flag(Flag::TimerDone));
    } else if (mTimerDuration < 0.0f) {
        return;
    }

    if (mTimer < mTimerDuration)
        return;

    mUnit->mFlags.setBit(UnitFlag(UnitFlag::IsCloneAttackEnabled));
    mState = 3;
}

// NON_MATCHING: the all-done scan merges the per-entry boolean accumulation and the early exit into
// a select instead of an AND followed by a separate test.
void PriestBossCloneCtrl::resetWhenAllDone() {
    if (mState != 5)
        return;

    if (mPool.entries.size() > 0) {
        bool allDone = true;
        for (s32 i = 0; i < mPool.entries.size(); ++i) {
            const Entry* entry = mPool.entries[i];
            if (entry->index == -1)
                return;
            allDone = allDone && entry->isDone;
            if (!entry->isDone)
                break;
        }
        if (!allDone)
            return;
    }

    mState = 1;
    mUnit->mFlags.resetBit(UnitFlag(UnitFlag::IsCloneAttackEnabled));
    mUnit->mFlags.resetBit(UnitFlag(UnitFlag::IsClonesSpawned));
    mTimer = 0;
    mRequests.clear();

    for (s32 i = 0; i < mPool.entries.size(); ++i)
        mPool.freeList.free(mPool.entries[i]);
    mPool.entries.clear();

    mUnit->mEntryIndexPairs.clear();
}

// NON_MATCHING: the request temporary is built before the pending/capacity checks and the
// ring-buffer push is not inlined; the original checks first and inlines the push.
bool PriestBossCloneCtrl::handleMessage(const ksys::Message& message) {
    if (!mReceiver.receive(message))
        return false;

    switch (mReceiver.mCommand) {
    case 1:
        if (mState != 4) {
            if (mState != 3)
                return true;
            mUnit->mFlags.resetBit(UnitFlag(UnitFlag::IsCloneAttackEnabled));
            mUnit->mFlags.setBit(UnitFlag(UnitFlag::IsClonesSpawned));
            mState = 4;
        }
        ++mPendingCount;
        return true;

    case 2:
    case 3:
        if (mPendingCount < 1)
            return true;
        if (mRequests.size() >= mRequests.capacity())
            return true;
        {
            Request request;
            request.type = mReceiver.mCommand;
            request.link = mReceiver.mTargetLink;
            request.isDone = mReceiver.mIsDone;
            mRequests.pushBack(request);
        }
        return true;

    case 4: {
        const s32 index = mUnit->findEntryIndexByLink(mReceiver.mTargetLink);
        for (s32 i = 0; i < mPool.entries.size(); ++i) {
            Entry* entry = mPool.entries[i];
            if (entry->index == index) {
                entry->isDone = 1;
                return true;
            }
        }
        return true;
    }

    case 5:
        if (mState != 4)
            return true;
        --mPendingCount;
        if (mPendingCount < 0)
            mPendingCount = 0;
        return true;

    case 6:
        mFlags.setBit(Flag(Flag::TimerDone));
        return true;

    default:
        return true;
    }
}

// NON_MATCHING: the entry-scan loop is rotated and uses a strength-reduced index; identical
// otherwise.
void PriestBossCloneCtrl::warpSleepingEntryActors(Request& request) {
    ksys::act::ActorLinkConstDataAccess mainActor;
    if (mUnit->mPhase == 3)
        mUnit->acquireEntryActor(1, &mainActor);
    else if (mUnit->mPhase == 1)
        mUnit->acquireEntryActor(2, &mainActor);

    if (!mainActor.hasProc())
        return;

    const sead::Vector3f pos = mainActor.getActorMtx().getTranslation();

    for (s32 i = 1; i < 9; ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!mUnit->acquireEntryActor(i + 2, &accessor) || !accessor.isStateSleep())
            continue;

        if (mPool.entries.isFull())
            break;

        Entry* entry = static_cast<Entry*>(mPool.freeList.alloc());
        entry->index = -1;
        entry->isDone = 0;
        mPool.entries.pushBack(entry);
        if (!entry)
            break;

        mUnit->warpSleepingEntryActorToPos(i + 2, pos);
        entry->index = i + 2;
        entry->isDone = request.isDone;
    }
}

// NON_MATCHING: the entry-scan loop is rotated and uses a strength-reduced index; identical
// otherwise.
void PriestBossCloneCtrl::warpSleepingEntryActorToLinkedActor(Request& request) {
    for (s32 i = 1; i < 9; ++i) {
        ksys::act::ActorLinkConstDataAccess entryAccessor;
        if (!mUnit->acquireEntryActor(i + 2, &entryAccessor))
            continue;
        if (!entryAccessor.isStateSleep())
            continue;

        ksys::act::ActorLinkConstDataAccess linkedAccessor;
        if (!ksys::act::acquireActor(&request.link, &linkedAccessor))
            continue;

        if (mPool.entries.isFull()) {
            linkedAccessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        } else {
            Entry* entry = static_cast<Entry*>(mPool.freeList.alloc());
            entry->index = -1;
            entry->isDone = 0;
            mPool.entries.pushBack(entry);
            if (entry) {
                mUnit->warpSleepingEntryActorToMtx(i + 2, linkedAccessor.getActorMtx());
                const s32 linkedIndex = mUnit->findEntryIndexByLink(request.link);
                mUnit->pushEntryIndexPair(linkedIndex, i + 2);
                entry->index = i + 2;
                entry->isDone = request.isDone;
            }
        }
        break;
    }
}

}  // namespace uking::act
