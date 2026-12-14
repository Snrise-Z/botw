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
    /// The bits of the unit's state flag word. The enumerators must stay in bit order;
    /// IsClonesSpawned is set once the boss's clones have been spawned, and the spawn action
    /// cannot finish while it is set.
    SEAD_ENUM(Flag, _0, _1, _2, _3, IsClonesSpawned, _5, _6, _7, _8, _9, _10)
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
