#pragma once

#include <basis/seadTypes.h>

#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProc;
}

namespace uking {

/// Keeps track of the boss actors that drive boss battle music, along with their BGM ID and
/// accumulated damage state.
class BossBgmMgr {
public:
    BossBgmMgr();
    ~BossBgmMgr();

    /// Stops tracking every actor.
    void reset();

    /// Updates the tracked actors and notifies the BGM controller of the aggregated state.
    void calc();

    /// Starts tracking `proc` for the BGM identified by `bgm_id`.
    void registerActor(ksys::act::BaseProc* proc, const u32* bgm_id);

    /// Marks `proc` as unregistered. It is dropped on the next calc if it has left its final state.
    void unregisterActor(ksys::act::BaseProc* proc);

    /// Records the damage state and flags of `proc`.
    void setDamageState(ksys::act::BaseProc* proc, u32 damage_state, bool flag_b, bool flag_c,
                        u32 flag_a);

private:
    struct Entry {
        Entry() { mLink.reset(); }

        /// Clears the link and all tracked state.
        void reset();

        /* 0x00 */ ksys::act::BaseProcLink mLink;
        /* 0x10 */ u32 mBgmId = 0;
        /* 0x14 */ u32 mFlagA = 0;
        /* 0x18 */ u32 mProcId = -1;
        /* 0x1c */ u32 mDamageState = 0;
        /* 0x20 */ u32 mOrder = 0;
        /* 0x24 */ bool mFlagB = false;
        /* 0x25 */ bool mFlagC = false;
        /* 0x26 */ bool mUnregistered = false;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x28);

    /* 0x000 */ Entry mEntries[4];
    /* 0x0a0 */ uking::act::SpinLock mLock;
    /* 0x0a4 */ u32 mCounter = 0;
};
KSYS_CHECK_SIZE_NX150(BossBgmMgr, 0xa8);

inline void BossBgmMgr::Entry::reset() {
    mLink.reset();
    mProcId = -1;
    mBgmId = 0;
    mFlagA = 0;
    mDamageState = 0;
    mOrder = 0;
    mFlagB = false;
    mFlagC = false;
    mUnregistered = false;
}

}  // namespace uking
