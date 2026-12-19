#pragma once

#include <container/seadRingBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"

namespace ksys {
class Message;
}

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

/// Shared state for the PriestBoss fight. Only the parts needed by the clone spawn actions have
/// been decompiled so far, so most of the layout is still unnamed.
class PriestBossMetaAIUnit {
public:
    /// The bits of the unit's state flag word that are named so far, in bit order. The word also
    /// uses bits 11 and 15, which PriestBossMetaAIRoot::notifyUnitAndEntriesOnPlayerValueChange
    /// sets from the player value and from a player vtable call; those are not modelled as
    /// enumerators yet. Bit 2 is not referenced by any decompiled code, so it is kept as Unused
    /// to keep the following enumerators on their original bit numbers.
    ///
    /// The names are derived from the code that touches the word: the sync/normal-mode switch
    /// (IsSyncMode), the entry actor damage handling (IsCloneDamaged), the clone attack selection
    /// (IsCloneAttackEnabled), the clone spawn state (IsClonesSpawned),
    /// PriestBossMetaAIUnit::setBattleArea (HasBattleArea), the boss battle room rotation receiver
    /// and the stage rotation selector (IsBossBattleRoomRotating), the bait item search
    /// (HasBaitItem), and the banana mode message receiver, whose command 0, 1 and 2 map to
    /// IsBananaModeRequested, IsBananaModeStarted and IsBananaMode. IsBananaMode gates the banana
    /// mode AI (tryChangeToBananaMode enters "バナナモード" while it is set and
    /// PriestBossCloneBananaMode::calc_ changes to "解除" while it is clear). IsClonesSpawned is
    /// tested by the clone spawn action's canFinish(), which may not finish while the boss's
    /// clones are spawned.
    SEAD_ENUM(Flag, IsSyncMode, IsCloneDamaged, Unused, IsCloneAttackEnabled, IsClonesSpawned,
              HasBattleArea, IsBossBattleRoomRotating, HasBaitItem, IsBananaMode,
              IsBananaModeStarted, IsBananaModeRequested)
    static_assert(Flag::IsClonesSpawned == 4);

    /// Acquires the unit's main actor into the given accessor.
    bool acquireActor(ksys::act::ActorLinkConstDataAccess* accessor);

    /// Acquires the entry actor with the given index into the given accessor.
    bool acquireEntryActor(s32 index, ksys::act::ActorLinkConstDataAccess* accessor);

    /// Warps the entry actor with the given index to `pos`.
    void warpSleepingEntryActorToPos(s32 index, const sead::Vector3f& pos);

    /// Warps the entry actor with the given index to `mtx`.
    void warpSleepingEntryActorToMtx(s32 index, const sead::Matrix34f& mtx);

    /// Returns the index of the entry actor that `link` refers to, or -1 if there is none.
    s32 findEntryIndexByLink(const ksys::act::BaseProcLink& link) const;

    /// Records a pair of entry actor indices for the current attack.
    void pushEntryIndexPair(s32 index_a, s32 index_b);

    /// Resets the entry actors' state.
    void resetEntryState();

    /// Returns whether `actor` is one of the two entry actors of the unit's current attack.
    bool isPairedEntryActorInCalc(ksys::act::Actor* actor) const;

    /// Returns the kind of search that the unit's active search behaviour performs.
    s32 getSearchKind() const;
    /// Returns the synchro attack type of the unit's active search, or 0 if there is none.
    s32 getSynchroAttackTypeMaybe() const;
    /// Returns the formation id of the unit's active search, or -1 if there is none.
    s32 getFormationIdMaybe() const;
    /// Returns the search slot state of the entry actor with the given index.
    s32 getEntrySearchSlotState(s32 index) const;
    /// Computes the search point for the entry actor with the given index.
    bool getFormationPosMaybe(sead::Vector3f* out, s32 index) const;
    /// Returns the unit number the search assigned to the entry actor with the given index.
    s32 getFormationUnitNumber(s32 index) const;
    /// Returns whether the iron ball has been hit often enough.
    bool isIronBallHitCountReachedMaybe() const;
    /// Returns whether the iron ball's wait-thunder time has elapsed.
    bool isAttackStartTimeMaybe() const;
    /// Advances the wait-thunder and reflected-iron-ball timers.
    void updatePhaseTimers();
    /// Returns whether the iron ball's attack timer has elapsed.
    bool isAttackTimerUp() const;
    /// Advances the iron ball's attack timer.
    void updateAttackTimer();
    /// Returns whether the actor behind `accessor` is the reflected iron ball the unit tracks.
    bool isReflectedIronBallMaybe(const ksys::act::ActorLinkConstDataAccess* accessor);

    /// Handles the boss part messages addressed to the unit.
    bool handleReceivedMessages(const ksys::Message& message);

private:
    // 0x00
    u8 _0[0x28];

public:
    /// Link to the actor the banana mode targets (the "TargetActor" of its child params).
    // 0x28
    ksys::act::BaseProcLink mTargetActorLink;

private:
    // 0x38
    u8 _38[0x3c - 0x38];

public:
    /// Index of the Priest Boss phase that is currently active (0 = first, 3 = fourth).
    // 0x3c
    s32 mPhase = 0;

private:
    // 0x40
    u8 _40[0x78 - 0x40];

public:
    /// Flags controlling the unit's state.
    // 0x78
    sead::BitFlag<u32> mFlags{};

private:
    // 0x7c
    u8 _7c[0x1a0 - 0x7c];

public:
    /// Transceiver id of the actor that runs the boss battle room, i.e. the destination of the
    /// "rotate the room" messages the boss parts send.
    // 0x1a0
    ksys::MesTransceiverId mBossBattleRoomTransceiverId;

private:
    // 0x1b8
    u8 _1b8[0x3f0 - 0x1b8];

public:
    /// Ring buffer of packed pairs of entry actor indices (see pushEntryIndexPair).
    // 0x3f0
    sead::RingBuffer<u64> mEntryIndexPairs;

private:
    // 0x408
    u8 _408[0x448 - 0x408];
};
KSYS_CHECK_SIZE_NX150(PriestBossMetaAIUnit, 0x448);

/// The battle area's center lowered by 4 units, i.e. the ground the boss and its weapons are
/// placed on. The boss's weapons are spawned and dropped at this position. Updated by
/// PriestBossMetaAIUnit::setBattleArea.
extern sead::Vector3f sBattleAreaGroundPos;

}  // namespace uking::act
