#pragma once

#include <aal/IAssetInfoReadable.h>
#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace xlink2 {
class UserInstance;
}

namespace ksys::xlink {

/// Manages an actor's ELink and SLink effects.
/// TODO: not fully decompiled yet; only the members used by decompiled code are modeled.
class ActorEffects {
public:
    enum class Flag {
        /// Set by armor actors while their model is synced with the actor wearing them; cleared
        /// while the game is paused.
        SyncedWithWearer = 1 << 2,
        /// Whether the actor's XLink effects are disabled (set by construction and by
        /// disableActorPhysicsAndTargeting; cleared by actions that manage their own effects).
        Disabled = 1 << 19,
    };

    void setSLinkAssetInfoReader(aal::IAssetInfoReadable* reader);

    /// Refreshes the actor's effects after the ELink/SLink assets changed.
    void refreshEffects();

    /// Resets the actor's ELink events.
    void resetELinkEvents();

    u8 _0[0x48];
    /// The user instance used for ELink properties.
    xlink2::UserInstance* mELinkUserInstance;  // 0x48
    /// The user instance used for SLink properties.
    xlink2::UserInstance* mSLinkUserInstance;  // 0x50
    u8 _58[0x74];                              // 0x58
    /// Flags that control the actor's effects.
    u32 mFlags;  // 0xcc
    u8 _d0[0x40];
};
KSYS_CHECK_SIZE_NX150(ActorEffects, 0x110);

}  // namespace ksys::xlink
