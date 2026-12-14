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

private:
    // 0x00
    u8 _0[0x78];

public:
    /// Flags controlling the unit's state.
    // 0x78
    sead::BitFlag<u32> mFlags{};
};

}  // namespace uking::act
