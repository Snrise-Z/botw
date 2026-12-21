#pragma once

#include <container/seadRingBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/System/actMessageReceiverBossBattleRoomRotate.h"
#include "Game/Actor/System/actMessageReceiverPriestBossBananaMode.h"
#include "Game/Actor/System/actMessageReceiverPriestBossIronBallCtrl.h"
#include "Game/Actor/System/actMessageReceiverPriestBossPhaseEndState.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actActorInstParams.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
namespace ai {
class RootAi;
}
}  // namespace ksys::act

namespace uking::ai {
class PriestBoss;
}

namespace uking::act {

class PriestBossMetaAIUnit;
class PriestBossSearchBase;

/// Searches an AI tree for the Priest Boss node that owns `unit`.
uking::ai::PriestBoss* findPriestBossAiInTree(PriestBossMetaAIUnit* unit,
                                              ksys::act::ai::RootAi* root_ai);

class PriestBossMetaAIUnit : public uking::AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(PriestBossMetaAIUnit, AITreeVariableBase)
public:
    /// Data needed to spawn the Priest Boss's parts.
    struct PartsActorCreateArg {
        sead::Vector3f pos;                     // 0x00
        ksys::act::Actor* actor = nullptr;      // 0x10
        const sead::SafeString* equip_item1{};  // 0x18
        const sead::SafeString* equip_item2{};  // 0x20
        const sead::SafeString* actor_name{};   // 0x28
    };
    KSYS_CHECK_SIZE_NX150(PartsActorCreateArg, 0x30);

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

    ~PriestBossMetaAIUnit() override;

    /// Acquires the entry actor with the given index into @a accessor.
    /// The body (0x71007194d4) has not been decompiled yet; only its signature is known.
    bool acquireEntryActor(s32 index, ksys::act::ActorLinkConstDataAccess* accessor);

    /// Acquires the unit's main actor into @a accessor.
    /// The body (0x71007194cc) has not been decompiled yet; only its signature is known.
    bool acquireActor(ksys::act::ActorLinkConstDataAccess* accessor);

    /// Warps the entry actor with the given index to @a pos.
    void warpSleepingEntryActorToPos(s32 index, const sead::Vector3f& pos);

    /// Warps the entry actor with the given index to @a mtx.
    void warpSleepingEntryActorToMtx(s32 index, const sead::Matrix34f& mtx);

    /// Returns the index of the entry actor that @a link refers to, or -1 if there is none.
    s32 findEntryIndexByLink(const ksys::act::BaseProcLink& link) const;

    /// Returns whether @a actor is one of the two entry actors of the unit's current attack.
    bool isPairedEntryActorInCalc(ksys::act::Actor* actor) const;

    bool createPartsActors(sead::Heap* heap, const PartsActorCreateArg& arg);

    /// Returns the kind of search that the unit's active search behaviour performs.
    s32 getSearchKind() const;
    /// Returns the synchro attack type of the unit's active search, or 0 if there is none.
    s32 getSynchroAttackTypeMaybe() const;
    /// Returns the formation id of the unit's active search, or -1 if there is none.
    s32 getFormationIdMaybe() const;
    /// Returns the search slot state of the entry actor with the given index.
    s32 getEntrySearchSlotState(s32 index) const;
    /// Returns whether the flag word at 0x80 has the bit of the given entry index set; indices
    /// outside 3 to 10 are always reported as clear.
    /// The body (0x7100719978) has not been decompiled yet; only its signature is known.
    bool isEntryFlagSet(s32 index) const;
    /// Computes the search point for the entry actor with the given index.
    bool getFormationPosMaybe(sead::Vector3f* out, s32 index) const;
    /// Returns the unit number the search assigned to the entry actor with the given index.
    s32 getFormationUnitNumber(s32 index) const;
    /// Returns the index of the entry actor that `actor` refers to, or -1 if there is none.
    s32 findEntryIndexByActor(ksys::act::Actor* actor) const;
    /// Records a pair of entry actor indices for the unit's current attack.
    void pushEntryIndexPair(s32 index_a, s32 index_b);
    /// Resets the entry actors' state.
    void resetEntryState();
    /// Returns whether the iron ball has been hit often enough.
    bool isIronBallHitCountReachedMaybe() const;
    /// Clears the number of times the iron ball was hit.
    void resetIronBallHitCount() { mIronBallHitCount = 0; }
    /// Returns whether the iron ball's wait-thunder time has elapsed.
    bool isAttackStartTimeMaybe() const;
    /// Advances the wait-thunder and reflected-iron-ball timers.
    void updatePhaseTimers();
    /// Returns whether the iron ball's attack timer has elapsed.
    bool isAttackTimerUp() const;
    /// Advances the iron ball's attack timer.
    void updateAttackTimer();
    /// Returns whether the actor behind @a accessor is the reflected iron ball the unit tracks.
    bool isReflectedIronBallMaybe(const ksys::act::ActorLinkConstDataAccess* accessor);

    /// Handles the boss part messages addressed to the unit.
    virtual bool handleReceivedMessages(const ksys::Message& message);

private:
    struct EntryActor {
        u32 type = 0;                             // 0x00
        uking::act::ActorInstParams inst_params;  // 0x08
        ksys::act::BaseProcLink base_proc_link;   // 0xe0
    };
    KSYS_CHECK_SIZE_NX150(EntryActor, 0xf0);

    /// A pair of entry actor indices recorded for the unit's current attack.
    struct EntryIndexPair {
        s32 a = 0;  // 0x00
        s32 b = 0;  // 0x04
    };
    KSYS_CHECK_SIZE_NX150(EntryIndexPair, 0x08);

    /// Per-phase bookkeeping for the boss's phase end state messages.
    struct PhaseStateCount {
        /// Set once the phase's life threshold has been reached and the phase was notified.
        u8 life_threshold_reached = 0;  // 0x00
        /// Set once a phase end state message for the phase was received.
        u8 message_received = 0;  // 0x01
        /// Net number of phase end state messages received for the phase.
        u8 message_count = 0;  // 0x02
    };
    KSYS_CHECK_SIZE_NX150(PhaseStateCount, 0x03);

    static constexpr s32 cNumEntries = 33;

    /// Returns the entry actor with the given index, or the first entry if it is out of range.
    EntryActor* getEntry(s32 index) const {
        return static_cast<u32>(index) < static_cast<u32>(mNumEntries) ? &mEntries[index] :
                                                                         &mEntries[0];
    }

    s32 mNumEntries = 0;                     // 0x08
    u8 _0c[0x10 - 0x0c];                     // 0x0c
    EntryActor* mEntries = nullptr;          // 0x10
    ksys::act::BaseProcLink mMainActorLink;  // 0x18

public:
    ksys::act::BaseProcLink mTargetActorLink;  // 0x28
    /// The phase index the unit's phase state was last initialised to; 4 (the phase that ends
    /// the fight) means that the state has not been initialised yet.
    s32 mStatePhase = 4;  // 0x38
    /// Index of the Priest Boss phase that is currently active (0 = first, 3 = fourth). The boss
    /// part AIs, such as PriestBossNormalMoveSelector, read it directly.
    s32 mPhase = 0;  // 0x3c
    /// Remaining life ratio of the active phase.
    f32 mLifeRatio = 0;  // 0x40

private:
    u8 _44[0x78 - 0x44];  // 0x44

public:
    /// Flags controlling the unit's state. The boss part AIs read and write this word directly.
    sead::BitFlag<u32> mFlags{};  // 0x78

private:
    u8 _7c[0x88 - 0x7c];  // 0x7c
    /// The search behaviour the unit is currently running.
    PriestBossSearchBase* mSearch = nullptr;  // 0x88
    u8 _90[0x1a0 - 0x90];                     // 0x90

public:
    /// Transceiver id of the actor that runs the boss battle room, i.e. the destination of the
    /// "rotate the room" messages the boss parts send.
    ksys::MesTransceiverId mBossBattleRoomTransceiverId;  // 0x1a0

private:
    MessageReceiverBossBattleRoomRotate mBossBattleRoomRotateReceiver;  // 0x1b8
    /// The rotation of the running boss battle room rotation.
    MessageReceiverBossBattleRoomRotate::Rotation mBossBattleRoomRotation;  // 0x200
    MessageReceiverPriestBossBananaMode mBananaModeReceiver;                // 0x208

public:
    /// Per-phase bookkeeping for the boss's phase end state.
    PhaseStateCount mPhaseEndState[5];  // 0x248

private:
    MessageReceiverPriestBossPhaseEndState mPhaseEndStateReceiver;  // 0x258
    u8 _2a8[0x2b0 - 0x2a8];                                         // 0x2a8

public:
    sead::FixedSafeString<128> mArrowName;  // 0x2b0
    /// Number of iron ball hits required to reach the threshold.
    s32 mIronBallHitCountRequired = 0;  // 0x348

private:
    /// Number of times the iron ball has been hit.
    s32 mIronBallHitCount = 0;  // 0x34c
    /// Counts down from the iron ball's wait-thunder time.
    ksys::Timer mWaitThunderTimer;  // 0x350
    /// Counts down while the iron ball attack is active.
    ksys::Timer mAttackTimer;                                     // 0x35c
    MessageReceiverPriestBossIronBallCtrl mIronBallCtrlReceiver;  // 0x368
    f32 mWaitThunderDuration = 0;                                 // 0x3c8
    u8 _3cc;                                                      // 0x3cc
    /// The iron ball the unit is tracking after it was reflected.
    ksys::act::BaseProcLink mReflectedIronBallLink;  // 0x3d0
    /// Counts down the remaining time the reflected iron ball is tracked.
    ksys::Timer mReflectedIronBallTimer;  // 0x3e0
    u8 _3ec[0x3f0 - 0x3ec];               // 0x3ec

public:
    /// Ring buffer of pairs of entry actor indices (see pushEntryIndexPair).
    sead::RingBuffer<EntryIndexPair> mEntryIndexPairs;  // 0x3f0

private:
    /// Backing array of mEntryIndexPairs. In the original it directly follows the 0x14-byte ring
    /// buffer at 0x404; sead's ring buffer has four bytes of tail padding, so it lands here.
    u64 mEntryIndexPairBuffer[6];       // 0x408
    f32 mGiantImpulseThresholdLv2 = 0;  // 0x438
    f32 mGiantImpulseDamageLv2 = 0;     // 0x43c
    f32 mGiantImpulseDamageLv3 = 0;     // 0x440

public:
    /// Set by the fourth-phase eye beam AI when its aim phase finished with the stand-up
    /// animation played and the player not being hurt. PriestBossActorGiantFouthRoot then picks
    /// the eye beam attack as the next attack and clears the flag again.
    bool mIsEyeBeamAttackRequested = false;  // 0x444
};
KSYS_CHECK_SIZE_NX150(PriestBossMetaAIUnit, 0x448);

/// The battle area's center lowered by 4 units, i.e. the ground the boss and its weapons are
/// placed on. The boss's weapons are spawned and dropped at this position. Updated by
/// PriestBossMetaAIUnit::setBattleArea.
extern sead::Vector3f sBattleAreaGroundPos;

}  // namespace uking::act
