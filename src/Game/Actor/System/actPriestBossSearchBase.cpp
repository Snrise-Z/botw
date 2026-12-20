#include "Game/Actor/System/actPriestBossSearchBase.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

sead::Vector3f PriestBossSearchBase::sSearchPoint = sead::Vector3f::zero;

// NON_MATCHING: the member initialisation stores are scheduled differently (the slot array is
// cleared with different base registers and the pool/receiver setup is interleaved differently);
// the resulting object is identical.
PriestBossSearchBase::PriestBossSearchBase() : mPool() {
    for (s32 i = 0; i < 9; ++i) {
        mSlots[i].state = 0;
        mSlots[i].target = 0;
    }

    mSearchRadius = 0.1f;
    mSearchPoint = sead::Vector3f::zero;
    mTimerDuration = 0.0f;
    mTimerIncrement = 0.0f;

    rebuildSlotPool();

    for (s32 i = 0; i < 9; ++i)
        mSlots[i] = {};
}

void PriestBossSearchBase::rebuildSlotPool() {
    for (s32 i = 0; i < mPool.entries.size(); ++i)
        mPool.freeList.free(mPool.entries[i]);
    mPool.entries.clear();

#pragma clang loop unroll(disable)
    for (s32 i = 0; i < 9; ++i) {
        Entry* entry = static_cast<Entry*>(mPool.freeList.alloc());
        entry->index = i;
        mPool.entries.pushBack(entry);
    }
}

// NON_MATCHING: the original inlines
// MessageReceiverPriestBossSearchSlotState::~MessageReceiverPriestBossSearchSlotState() into
// this destructor; that destructor is defined out of line, so this one calls it instead.
// Codegen only.
PriestBossSearchBase::~PriestBossSearchBase() = default;

// NON_MATCHING: the actor link access and the search point computation are scheduled in a
// different order and use different registers; the computed values are identical.
void PriestBossSearchBase::start(s32 arg, f32 timerDuration, f32 timerIncrement) {
    mStartArg = arg;
    mTimerDuration = timerDuration;
    mTimerIncrement = timerIncrement;
    mSequence = (mSequence + 1) % 10000;

    for (s32 i = 0; i < 9; ++i) {
        mSlots[i].state = 1;
        mSlots[i].target = 0;
        mSlots[i].timer = 0.0f;
        mSlots[i].done = false;
    }

    reset();
    mFlags.setDirect(1 << Flag(Flag::Active));

    ksys::act::ActorLinkConstDataAccess accessor;
    if (mUnit->acquireActor(&accessor))
        mSearchPoint = accessor.getActorMtx().getTranslation();
    else
        mSearchPoint = sead::Vector3f::zero;

    mSearchRadius = 1.0f;
    if (mUnit->acquireEntryActor(2, &accessor)) {
        ksys::act::BaseProcLink link;
        accessor.linkAcquire(&link);
        if (auto* actor = sead::DynamicCast<ksys::act::Actor>(link.getProc(nullptr, nullptr))) {
            if (actor->getNavMeshCharacter()) {
                auto* navmesh = actor->getNavMeshCharacter();
                mSearchRadius = navmesh->getSearchRadius() * navmesh->getSearchRadiusScale();
            }
        }
        link.reset();
    }

    mSearchCount = 0;
    mSearchRadius *= 1.5f;
}

void PriestBossSearchBase::setMetaAIUnit(PriestBossMetaAIUnit* unit) {
    mUnit = unit;
    mSearchPoint = sSearchPoint;
}

// NON_MATCHING: the zero result is materialised in the full-width result register instead of the
// 32-bit one; the returned value is identical.
s32 PriestBossSearchBase::getSearchKind() const {
    return 0;
}

s32 PriestBossSearchBase::getSearchSlotState(s32 index) const {
    const s32 slot = static_cast<u32>(index - 2) < 9 ? index - 2 : 0;
    return mSlots[slot].state;
}

void PriestBossSearchBase::getSearchPoint(sead::Vector3f*, s32) const {}

void PriestBossSearchBase::updateSlots() {
    if (!mFlags.isOnBit(Flag(Flag::AllFinished)))
        advanceSlotStates();
}

// NON_MATCHING: the message command and the entry index are evaluated in a different order and
// kept in different registers (the original reloads the command after the table lookup); the
// handled commands and the resulting flags are identical.
bool PriestBossSearchBase::onMessage(const ksys::Message& message) {
    if (!mReceiver.receive(message))
        return false;

    const auto& slot = mReceiver.getSlot();
    const s32 found = mUnit->findEntryIndexByLink(slot.link);
    const s32 index = static_cast<u32>(found - 2) < 9 ? found - 2 : 0;

    const s32 command = static_cast<s32>(slot.index);
    if (command == 5) {
        mFlags.setBit(Flag(Flag::ResetRequested));
    } else {
        const auto* entry = getSearchSlotStateEntry(mSlots[index].state);
        if (entry->target == command)
            mSlots[index].target = entry->target;
        if (command != 2)
            return true;
        mFlags.resetBit(Flag(Flag::Active));
    }

    return true;
}

// NON_MATCHING: the pool rebuilding loop and the shuffle bounds checks use different registers
// and the checks are expressed with the opposite condition; the rebuilt pool is identical.
void PriestBossSearchBase::reset() {
    rebuildSlotPool();

    for (s32 i = 0; i < 9; ++i) {
        const s32 j = static_cast<s32>(sead::GlobalRandom::instance()->getU32(9));
        if (i != j && i < mPool.entries.size() && j < mPool.entries.size())
            mPool.entries.swap(i, j);
    }
}

// NON_MATCHING: the state argument is spilled to the stack across the lazy table initialisation
// instead of being kept in a callee-saved register; the table and the lookup are identical.
const PriestBossSearchBase::SearchSlotStateEntry*
PriestBossSearchBase::getSearchSlotStateEntry(s32 state) const {
    static const SearchSlotStateEntry sEntries[9] = {
        {updateSearchSlotWaitSleep, 0, 0, true, false},
        {updateSearchSlotWaitSleep, 1, 2, true, false},
        {updateSearchSlotWaitSleep, 2, 3, true, false},
        {updateSearchSlotTimer, 0, 4, false, false},
        {updateSearchSlotWaitSleep, 3, 5, true, false},
        {updateSearchSlotWaitSleep, 0, 6, true, false},
        {updateSearchSlotWaitSleep, 4, 7, true, false},
        {updateSearchSlotWaitSleep, 0, 0, true, true},
        {updateSearchSlotWaitSleep, 0, 0, false, true},
    };

    return &sEntries[static_cast<u32>(state) < 9 ? state : 0];
}

void PriestBossSearchBase::updateSearchSlotWaitSleep(PriestBossSearchBase* self, s32 index) {
    const s32 slot = static_cast<u32>(index) < 9 ? index : 0;

    SearchSlot& s = self->mSlots[slot];
    if (s.done)
        return;

    const auto* entry = self->getSearchSlotStateEntry(s.state);
    if (s.target == entry->target) {
        s.done = true;
    } else {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!self->mUnit->acquireEntryActor(index + 2, &accessor) || accessor.isStateSleep())
            s.done = true;
    }
}

// NON_MATCHING: the delta frame is read from the in-repo VFR member, which sits at a different
// offset than in the original; the timer accumulation is identical.
void PriestBossSearchBase::updateSearchSlotTimer(PriestBossSearchBase* self, s32 index) {
    const s32 slot = static_cast<u32>(index) < 9 ? index : 0;

    SearchSlot& s = self->mSlots[slot];
    if (s.done)
        return;

    // The original looks the entry up here even though the result is unused.
    self->getSearchSlotStateEntry(s.state);

    s.timer += ksys::VFR::instance()->getDeltaFrame();

    const f32 limit =
        self->mTimerDuration +
        self->mTimerIncrement * static_cast<f32>(self->mPool.entries.unsafeAt(index)->index);
    if (s.timer >= limit) {
        s.done = true;
    } else {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!self->mUnit->acquireEntryActor(index + 2, &accessor) || accessor.isStateSleep())
            s.done = true;
    }
}

// NON_MATCHING: the last slot's done flag is normalised to a boolean instead of being returned
// as loaded; the decision is otherwise identical.
bool PriestBossSearchBase::areAllSearchSlotsInStateAndDone(s32 state) const {
    // The original keeps the searched state on the stack rather than in a register; reading it
    // through a volatile copy reproduces that.
    volatile s32 stateCopy = state;
    for (s32 i = 0; i < 9; ++i) {
        if (mSlots[i].state != stateCopy || !mSlots[i].done)
            return false;
    }
    return true;
}

bool PriestBossSearchBase::areAllSearchSlotsFinished() const {
    for (s32 i = 0; i < 9; ++i) {
        if (getSearchSlotStateEntry(mSlots[i].state)->finished != true)
            return false;
    }
    return true;
}

// NON_MATCHING: the state argument is spilled to the stack instead of being kept in a register,
// so every comparison reloads it; the checks themselves are identical.
bool PriestBossSearchBase::isAnySearchSlotInState(s32 state) const {
    return mSlots[0].state == state || mSlots[1].state == state || mSlots[2].state == state ||
           mSlots[3].state == state || mSlots[4].state == state || mSlots[5].state == state ||
           mSlots[6].state == state || mSlots[7].state == state || mSlots[8].state == state;
}

// NON_MATCHING: the per-slot loops use different stack offsets and register allocation and the
// actor scan starts with a different induction variable; the state transitions are identical.
void PriestBossSearchBase::advanceSlotStates() {
    if (areAllSearchSlotsFinished()) {
        mFlags.setBit(Flag(Flag::AllFinished));
        return;
    }

    if (mFlags.isOnBit(Flag(Flag::ResetRequested))) {
        for (s32 i = 0; i < 9; ++i) {
            mSlots[i].state = 8;
            mSlots[i].target = 0;
            mSlots[i].timer = 0.0f;
            mSlots[i].done = false;
        }
    }

    for (s32 i = 0; i < 9; ++i) {
        const auto* entry = getSearchSlotStateEntry(mSlots[i].state);
        if (entry->update)
            entry->update(this, i);
    }

    s32 commonState = 7;
    for (s32 i = 0; i < 9; ++i) {
        SearchSlot& s = mSlots[i];
        if (!s.done)
            continue;

        const auto* entry = getSearchSlotStateEntry(s.state);
        if (entry->finished)
            continue;

        if (entry->canStay) {
            commonState = s.state;
        } else {
            s.state = entry->nextState;
            s.target = 0;
            s.timer = 0.0f;
            s.done = false;
        }
    }

    if (commonState == 7)
        return;

    const auto* entry = getSearchSlotStateEntry(commonState);
    if (!areAllSearchSlotsInStateAndDone(commonState))
        return;

    s32 nextState = entry->nextState;
    if (nextState == 2) {
        for (s32 i = 3; i < 11; ++i) {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (!mUnit->acquireEntryActor(i, &accessor) || !accessor.isStateSleep())
                continue;

            sead::Vector3f pos;
            getSearchPoint(&pos, i);
            mUnit->warpSleepingEntryActorToPos(i, pos);
        }
        nextState = entry->nextState;
    }

    for (s32 i = 0; i < 9; ++i) {
        mSlots[i].state = nextState;
        mSlots[i].target = 0;
        mSlots[i].timer = 0.0f;
        mSlots[i].done = false;
    }
}

}  // namespace uking::act
