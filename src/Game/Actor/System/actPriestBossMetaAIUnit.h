#pragma once

#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

/// Shared state for the PriestBoss fight. Only the parts needed by the clone spawn actions have
/// been decompiled so far, so most of the layout is still unnamed.
class PriestBossMetaAIUnit {
public:
    /// The bits of the unit's state flag word, in bit order. Bit 2 is not referenced by any
    /// decompiled code yet.
    ///
    /// The names are derived from the code that touches the word: the sync/normal-mode switch
    /// (IsSyncMode), the entry actor damage handling (IsCloneDamaged), the clone attack selection
    /// (IsCloneAttackEnabled, IsCloneAttackInProgress), the clone spawn state (IsClonesSpawned),
    /// PriestBossMetaAIUnit::setBattleArea (HasBattleArea), the boss battle room rotation receiver
    /// and the stage rotation selector (IsBossBattleRoomRotating), the bait item search
    /// (HasBaitItem) and the banana mode message receiver (IsBananaModeActive,
    /// IsBananaModeRequested). IsClonesSpawned is tested by the clone spawn action's canFinish(),
    /// which may not finish while the boss's clones are spawned.
    SEAD_ENUM(Flag, IsSyncMode, IsCloneDamaged, Unused, IsCloneAttackEnabled, IsClonesSpawned,
              HasBattleArea, IsBossBattleRoomRotating, HasBaitItem, IsCloneAttackInProgress,
              IsBananaModeActive, IsBananaModeRequested)
    static_assert(Flag::IsClonesSpawned == 4);

    /// Acquires the unit's main actor into the given accessor.
    bool acquireActor(ksys::act::ActorLinkConstDataAccess* accessor);

private:
    // 0x00
    u8 _0[0x78];

public:
    /// Flags controlling the unit's state.
    // 0x78
    sead::BitFlag<u32> mFlags{};
};

}  // namespace uking::act
