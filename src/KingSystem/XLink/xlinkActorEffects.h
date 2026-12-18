#pragma once

#include <aal/IAssetInfoReadable.h>
#include <basis/seadTypes.h>
#include <xlink2/xlink2UserInstanceELink.h>
#include <xlink2/xlink2UserInstanceSLink.h>
#include "KingSystem/Utils/Types.h"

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
        /// Set while the actor is frozen solid (e.g. by FreezedInIce).
        Frozen = 1 << 11,
    };

    void setSLinkAssetInfoReader(aal::IAssetInfoReadable* reader);

    /// Refreshes the actor's effects after the ELink/SLink assets changed.
    void refreshEffects();

    /// Resets the actor's ELink events.
    void resetELinkEvents();

    /// Puts the actor's effects to sleep. @a reason selects which sleep flag is set; the meaning
    /// of the flags is not known yet.
    void sleep(s32 reason);

    /// Stops the actor's voice sounds, emits the "Disappear_Ancient" SLink effect and updates the
    /// effects' flags. Used by the Vanish action for actors that have ancient disappear effects.
    /// The body (0x7101230e18) has not been decompiled yet; only its signature is known.
    void emitDisappearAncientEffect();

    u8 _0[0x48];
    /// The user instance used for ELink properties.
    xlink2::UserInstanceELink* mELinkUserInstance;  // 0x48
    /// The user instance used for SLink properties.
    xlink2::UserInstanceSLink* mSLinkUserInstance;  // 0x50
    u8 _58[0x74];                                   // 0x58
    /// Flags that control the actor's effects.
    u32 mFlags;  // 0xcc
    u8 _d0[0x40];
};
KSYS_CHECK_SIZE_NX150(ActorEffects, 0x110);

}  // namespace ksys::xlink
