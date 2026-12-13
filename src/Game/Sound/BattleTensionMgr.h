#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>

#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProc;
}

namespace uking {

/// Returns the distance category of the actor tracked by `link`, used to weight the battle tension.
s32 getBattleTensionDistanceType(const ksys::act::BaseProcLink* link);

/// Returns the sound number that identifies the BGM of the current stage.
s32 getSoundNumberForStage();

/// Whether the current stage is the Trial of the Sword (EnduranceDungeon).
extern bool gIsEnduranceDungeon;

/// Tracks the actors that contribute to the battle music tension and aggregates their state.
class BattleTensionMgr {
public:
    BattleTensionMgr();
    ~BattleTensionMgr();

    /// Stops tracking every actor.
    void reset();

    /// Updates the tracked actors and forwards the aggregated tension state to the BGM group.
    void calc();

    /// Starts tracking `proc`.
    void addActor(ksys::act::BaseProc* proc);

    /// Marks `proc` as unregistered. It is dropped on the next calc if it has left its final state.
    void releaseActor(ksys::act::BaseProc* proc);

private:
    struct Entry {
        Entry() {
            mTimer = 0.0f;
            mDistanceType = -1;
            mUnregistered = false;
            mLink.reset();
        }

        /// Clears the link and all tracked state.
        void reset() {
            mLink.reset();
            mTimer = 0.0f;
            mDistanceType = -1;
            mUnregistered = false;
        }

        /* 0x00 */ ksys::act::BaseProcLink mLink;
        /// Time left before the entry is dropped; refreshed while the actor stays nearby.
        /* 0x10 */ f32 mTimer;
        /// Distance category of the actor.
        /* 0x14 */ s32 mDistanceType;
        /* 0x18 */ bool mUnregistered;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x20);

    /* 0x000 */ sead::SafeArray<Entry, 32> mEntries;
    /// Per-category enemy counters, summed into the state's enemy level.
    /* 0x400 */ sead::SafeArray<s32, 3> mEnemyCount;
    /// Sum of the rank-weighted scores of the tracked enemies.
    /* 0x40c */ s32 mTension = 0;
    /// Rank-weighted scores, indexed by the distance category of the enemy.
    /* 0x410 */ sead::SafeArray<s32, 3> mTensionByDistance;
    /* 0x41c */ uking::act::SpinLock mLock;
    /// Set by other battle code while a battle is in progress.
    /* 0x420 */ bool mIsInBattle = false;
    /// Whether an Assassin enemy was seen.
    /* 0x421 */ bool mHasAssassin = false;
    /// Whether a powerful enemy (Assassin or Lynel) was seen.
    /* 0x422 */ bool mHasStrongEnemy = false;
    /// Whether a Guardian Mini was seen.
    /* 0x423 */ bool mHasGuardianMini = false;
};
KSYS_CHECK_SIZE_NX150(BattleTensionMgr, 0x428);

}  // namespace uking
