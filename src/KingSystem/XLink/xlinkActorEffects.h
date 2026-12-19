#pragma once

#include <aal/IAssetInfoReadable.h>
#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2UserInstanceELink.h>
#include <xlink2/xlink2UserInstanceSLink.h>
#include "KingSystem/Utils/Types.h"

namespace al {
class ByamlIter;
}

namespace ksys::act {
class Actor;
}

namespace ksys::xlink {

class PropertyTable;

/// Manages an actor's ELink and SLink effects.
/// TODO: not fully decompiled yet; only the members used by decompiled code are modeled.
class ActorEffects {
public:
    enum class Flag {
        /// Set when the actor's XLink setting resolved to a regular actor property table (cleared
        /// for environment/reaction/remains property tables and for EnvSeEmitPoint).
        HasActorPropertyTable = 1 << 1,
        /// Set by armor actors while their model is synced with the actor wearing them; cleared
        /// while the game is paused.
        SyncedWithWearer = 1 << 2,
        /// Set while the actor is frozen solid (e.g. by FreezedInIce).
        Frozen = 1 << 11,
        /// Whether the actor's XLink effects are disabled (set by construction and by
        /// disableActorPhysicsAndTargeting; cleared by actions that manage their own effects).
        Disabled = 1 << 19,
        /// Set by init_ for actors that use the ConstrainedActor property table.
        ConstrainedActor = 1 << 22,
        /// Set by init_ for NPC actors.
        Npc = 1 << 23,
        /// Set by init_ unless the actor uses the EnvSeEmitPoint property table.
        GeneralPropertyTable = 1 << 24,
    };

    /// Selects the actor's XLink property table from its category or XLink setting and stores it
    /// through @a property_table, updating the effect flags accordingly.
    void init_(const al::ByamlIter& iter, PropertyTable** property_table);

    void setSLinkAssetInfoReader(aal::IAssetInfoReadable* reader);

    /// Refreshes the actor's effects after the ELink/SLink assets changed.
    void refreshEffects();

    /// Returns whether the ELink or SLink user instance is active or still needs to be updated.
    bool x_1();
    /// Returns whether both the ELink and SLink user instances are idle.
    bool x_2();

    /// Resets the actor's ELink events.
    void resetELinkEvents();

    /// Puts the actor's effects to sleep. @a reason selects which sleep flag is set; the meaning
    /// of the flags is not known yet.
    void sleep(s32 reason);

    /// Stops the actor's voice sounds, emits the "Disappear_Ancient" SLink effect and updates the
    /// effects' flags. Used by the Vanish action for actors that have ancient disappear effects.
    /// The body (0x7101230e18) has not been decompiled yet; only its signature is known.
    void emitDisappearAncientEffect();

    u8 _0[0x8];  // 0x00
    /// The actor these effects belong to.
    act::Actor* mActor;  // 0x08
    u8 _10[0x38];        // 0x10
    /// The user instance used for ELink properties.
    xlink2::UserInstanceELink* mELinkUserInstance;  // 0x48
    /// The user instance used for SLink properties.
    xlink2::UserInstanceSLink* mSLinkUserInstance;  // 0x50
    u8 _58[0x10];                                   // 0x58
    /// The XLink property table selected for the actor.
    PropertyTable* mPropertyTable;  // 0x68
    u8 _70[0x5c];                   // 0x70
    /// Flags that control the actor's effects.
    u32 mFlags;  // 0xcc
    /// The XLink actor category (0 = normal, 1 = pre-actor, 2 = clustered renderer, 3 = event
    /// actor).
    s32 mCategory;  // 0xd0
    u8 _d4[0x3c];   // 0xd4
};
KSYS_CHECK_SIZE_NX150(ActorEffects, 0x110);

}  // namespace ksys::xlink
