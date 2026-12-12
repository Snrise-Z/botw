#include "Game/Sound/BossBgmMgr.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Sound/sndBattleBgmGroup.h"

namespace uking {

BossBgmMgr::BossBgmMgr() = default;

BossBgmMgr::~BossBgmMgr() = default;

void BossBgmMgr::reset() {
    for (auto& entry : mEntries)
        entry.reset();
}

// NON_MATCHING: only register allocation and instruction selection differ. The control flow and
// arithmetic are the same, but the compiler assigns the entry indices and the flags-check result to
// different registers and omits a couple of array bounds guards the original emitted.
void BossBgmMgr::calc() {
    const u32 gauge_actor_id = ui::getMainScreenGaugeActorIdMaybe();

    s32 reset_index = -1;
    s32 matching_index = -1;
    s32 newest_index = -1;
    u32 newest_order = 0;

    for (s32 i = 0; i < 4; ++i) {
        Entry& entry = mEntries[i];
        if (!entry.mLink.hasProcInCalcState()) {
            entry.reset();
            continue;
        }

        if (entry.mUnregistered) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&entry.mLink, &accessor);

            if (accessor.checkFlag2(0x1a)) {
                reset_index = i;
            } else if (!accessor.checkFlag2(0x1f)) {
                entry.reset();
                continue;
            }
        }

        if (gauge_actor_id == entry.mProcId)
            matching_index = i;
        if (entry.mOrder > newest_order) {
            newest_index = i;
            newest_order = entry.mOrder;
        }
    }

    u32 bgm_id = 0;
    if (matching_index >= 0)
        bgm_id = mEntries[matching_index].mBgmId;
    else if (newest_index >= 0)
        bgm_id = mEntries[newest_index].mBgmId;

    ksys::snd::BossBgmState state{};
    state.bgm_id = bgm_id;

    u32 max_state = 0;
    bool done = false;
    for (s32 i = 0; i < 4; ++i) {
        Entry& entry = mEntries[i];
        if (entry.mBgmId == bgm_id) {
            if (entry.mDamageState > max_state) {
                max_state = entry.mDamageState;
                state.damage_state = entry.mDamageState;
            }
            if (entry.mFlagB)
                state.flag_b = entry.mFlagB;
            if (entry.mFlagC && !done) {
                bool all_set = true;
                for (s32 j = 0; j < 4; ++j) {
                    if (j == i)
                        continue;
                    if (mEntries[j].mBgmId != entry.mBgmId)
                        continue;
                    if (!mEntries[j].mFlagC) {
                        all_set = false;
                        break;
                    }
                }
                done = all_set;
                state.flag_done = all_set;
                state.flag_a = entry.mFlagA;
            }
        }

        entry.mDamageState = 0;
        entry.mFlagC = false;
        entry.mFlagB = false;
    }

    if (auto* group = ksys::snd::getBattleBgmGroup())
        group->setBossBgmState(state);

    if (reset_index >= 0)
        mEntries[reset_index].reset();
}

// NON_MATCHING: only register allocation and instruction selection differ -- the original compiler
// kept the entry index in a single register, emitted a redundant array bounds guard on the
// free-slot path, and shared one unlock block between the two exit paths.
void BossBgmMgr::registerActor(ksys::act::BaseProc* proc, const u32* bgm_id) {
    mLock.lock();

    s32 index = -1;
    for (s32 i = 0; i < 4; ++i) {
        if (mEntries[i].mLink.hasProcById(proc)) {
            mEntries[i].mUnregistered = false;
            mEntries[i].mOrder = ++mCounter;
            mLock.unlock();
            return;
        }
        if (index < 0 && !mEntries[i].mLink.hasProc())
            index = i;
    }

    if (index < 0) {
        mLock.unlock();
        return;
    }

    Entry& entry = mEntries[index];
    entry.reset();
    entry.mLink.acquire(proc, false);
    entry.mBgmId = *bgm_id;
    entry.mProcId = proc->getId();
    entry.mOrder = ++mCounter;
    mLock.unlock();
}

void BossBgmMgr::unregisterActor(ksys::act::BaseProc* proc) {
    mLock.lock();

    const u32 proc_id = proc->getId();
    for (s32 i = 0; i < 4; ++i) {
        if (proc_id == mEntries[i].mProcId) {
            mEntries[i].mUnregistered = true;
            break;
        }
    }

    mLock.unlock();
}

void BossBgmMgr::setDamageState(ksys::act::BaseProc* proc, u32 damage_state, bool flag_b,
                                bool flag_c, u32 flag_a) {
    const u32 proc_id = proc->getId();

    s32 index = -1;
    for (s32 i = 0; i < 4; ++i) {
        if (proc_id == mEntries[i].mProcId) {
            index = i;
            break;
        }
    }

    if (index < 0)
        return;

    Entry& entry = mEntries[index];
    entry.mFlagC = flag_c;
    entry.mDamageState = damage_state;
    entry.mFlagA = flag_a;
    entry.mFlagB = flag_b;
}

}  // namespace uking
