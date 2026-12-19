#pragma once

#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::ai {
class DragonFireRoot;
}

namespace uking::act {

/// Manages the DLC "Dragon Challenge" (the Rito part of the Champions' Ballad): tracks the
/// dragons that are part of the challenge and the xlink/effect handles attached to them.
class DragonChallengeMgr {
    SEAD_SINGLETON_DISPOSER(DragonChallengeMgr)
    /// The dragon AI hands the effect holder actor over to the manager when it enters.
    friend class ai::DragonFireRoot;

public:
    DragonChallengeMgr() {
        findDungeon129Location();
        clearDropWait();
    }
    virtual ~DragonChallengeMgr();

    /// Searches the world for the actor named "Dungeon129" and stores its position.
    void findDungeon129Location();

    void clearDropWait();

    /// Increments the number of active dragons and returns the previous count.
    s32 incrementActiveCount();
    /// Decrements the number of active dragons; when the count drops to zero the horn effects are
    /// faded. Returns the previous count.
    s32 decRefAndFadeHornXLinks();

    void emitHornXLink(s32 idx);
    void emitXLink(s32 idx);
    /// Fades or kills the ELink of the effect at `idx` (the SLink is always faded).
    void fadeOrKillXLink(s32 idx, bool fade);
    void updateEffectsMtx(const sead::Matrix34f& mtx);

    void setStateFlag(u32 bit, bool on);
    void setAllStateFlags(bool on);
    void setStateFlagBit(u32 bit);
    void clearStateFlag(u32 bit);
    bool testStateFlag(u32 bit);

    /// Position of the "Dungeon129" actor, found by findDungeon129Location().
    const sead::Vector3f& getDungeon129Pos() const { return mDungeon129Pos; }

    bool isDropWaitActive();
    void startDropWaitTimer(f32 value);
    bool updateDropWaitTimer();

private:
    // 0x28
    ksys::act::Actor* mActor = nullptr;
    // 0x30
    ksys::act::BaseProcLink mProcLink;
    // 0x40
    sead::Atomic<s32> mActiveCount{0};
    // 0x48
    sead::CriticalSection mCS;
    // 0x88
    sead::Vector3f mDungeon129Pos = sead::Vector3f::zero;
    // 0x98
    eft::Effect mEffects[3];
    // 0xf8
    u32 mStateFlags = 0;
    // 0xfc
    sead::Matrix34f mMtx = sead::Matrix34f::zero;
    // 0x12c (read/written by updateDragonChallengeEffects; meaning not clear yet)
    u32 _12c = 0;
    // 0x130
    ksys::Timer mDropWaitTimer;
};
KSYS_CHECK_SIZE_NX150(DragonChallengeMgr, 0x140);

}  // namespace uking::act
