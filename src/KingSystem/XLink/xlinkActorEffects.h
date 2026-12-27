#pragma once

#include <aal/IAssetInfoReadable.h>
#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2PtclResourceAccessorELink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2UserInstanceELink.h>
#include <xlink2/xlink2UserInstanceSLink.h>
#include "KingSystem/Utils/Types.h"

namespace al {
class ByamlIter;
}

namespace gsys {
class Model;
}

namespace ksys::act {
class Actor;
}

namespace ksys::snd {
class ActorVoice;
class ResourceList;
}  // namespace ksys::snd

namespace ksys::xlink {

class ActorXLinkInstanceBuilder;
class ActorXLinkUser;
class FootStepProc;
class PropertyTable;

/// Manages an actor's ELink and SLink effects.
/// TODO: not fully decompiled yet; the fields not used by decompiled code are left unnamed.
class ActorEffects {
public:
    enum class Flag {
        /// Set when the actor's XLink setting resolved to a regular actor property table (cleared
        /// for environment/reaction/remains property tables and for EnvSeEmitPoint).
        HasActorPropertyTable = 1 << 1,
        /// Set by armor actors while their model is synced with the actor wearing them; cleared
        /// while the game is paused.
        SyncedWithWearer = 1 << 2,
        /// Set by the constructor; the meaning has not been observed elsewhere yet.
        Unknown3 = 1 << 3,
        /// Set for SoundSystemActor actors.
        SoundSystemActor = 1 << 9,
        /// Set by prepareDelete while the actor's effects are being torn down.
        PreparingDelete = 1 << 10,
        /// Set while the actor is frozen solid (e.g. by FreezedInIce).
        Frozen = 1 << 11,
        /// Set by refreshEffects when the actor is inside a sound shielding area.
        InSoundShieldingArea = 1 << 14,
        /// Set by the constructor and cleared for actors whose sound setup reports no indoor
        /// occlusion.
        IndoorOcclusion = 1 << 15,
        /// Set for large actors (Guardian, GiantEnemy, Dragon, Sandworm) and for map constants.
        LargeActor = 1 << 16,
        /// Whether the actor's XLink effects are disabled (set by construction and by
        /// disableActorPhysicsAndTargeting; cleared by actions that manage their own effects).
        Disabled = 1 << 19,
        /// Set by prepareDelete when the actor has no SLink user instance.
        NoSLinkUser = 1 << 21,
        /// Set by init_ for actors that use the ConstrainedActor property table.
        ConstrainedActor = 1 << 22,
        /// Set by init_ for NPC actors.
        Npc = 1 << 23,
        /// Set by init_ unless the actor uses the EnvSeEmitPoint property table.
        GeneralPropertyTable = 1 << 24,
        /// Set for actors that carry the XLink tag 0xf42c303.
        SpecialTag = 1 << 26,
    };

    explicit ActorEffects(const ActorXLinkInstanceBuilder& builder);

    /// Initializes the actor's XLink users after their names have been resolved by the builder.
    void init(const ActorXLinkInstanceBuilder& builder, const sead::SafeString& elink_user,
              const sead::SafeString& slink_user, sead::Heap* heap);

    /// Selects the actor's XLink property table from its category or XLink setting and stores it
    /// through @a property_table, updating the effect flags accordingly.
    void init_(const al::ByamlIter& iter, PropertyTable** property_table);

    /// Adds or removes @a reason from the actor's sleep mask and re-activates the user instances
    /// when the mask becomes empty again.
    void toggle(s32 reason);

    /// Creates the actor's asset readers and user instances after it has been constructed.
    void initAfterActorConstruct(sead::Heap* heap);

    void setSLinkAssetInfoReader(aal::IAssetInfoReadable* reader);

    /// Borrows the narrow name or length-prefixed wide name until the effects are refreshed.
    void setActionName(const void* name_data, bool, bool is_wide, bool);

    /// Fades the actor's looping effects and stops its sounds before the actor is deleted.
    void prepareDelete();

    /// Puts the actor's ELink user instance to sleep unless it is already asleep.
    void sleepELink();

    /// Refreshes the actor's effects after the ELink/SLink assets changed.
    void refreshEffects();

    /// Sets @a property to @a value on both the ELink and the SLink user instance. When
    /// @a force is false, the property is only set if it is assigned in the actor's XLink
    /// resource.
    void setPropertyValue(u32 property, f32 value, bool force);

    /// Returns whether the ELink or SLink user instance is active or still needs to be updated.
    bool isAnyUserInstanceActive();
    /// Returns whether both the ELink and SLink user instances are idle.
    bool areUserInstancesIdle();

    /// Resets the actor's ELink events.
    void resetELinkEvents();

    /// Puts the actor's effects to sleep. @a reason selects which sleep flag is set; the meaning
    /// of the flags is not known yet.
    void sleep(s32 reason);

    /// Puts the actor's user instances to sleep once its mask has been filled in.
    void sleep_();

    /// Adds @a reason to the actor's sleep mask, putting the effects to sleep if this is the first
    /// reason.
    void setMask(s32 reason);

    /// Refreshes the actions played on the actor's ELink and SLink user instances after the AI
    /// changed the actor's current action. @a name is the name of the action that the actor
    /// entered and @a context is the name of the AI node that contains it.
    void prepareAIChangeMaybe(const char* name, const char* context);

    /// Fills @a arg with the data xlink2 needs to create the actor's user instances.
    void initCreateArg(const ActorXLinkInstanceBuilder& builder,
                       xlink2::UserInstance::CreateArg* arg, sead::Heap* heap);

    /// Stops the actor's voice sounds, emits the "Disappear_Ancient" SLink effect and updates the
    /// effects' flags. Used by the Vanish action for actors that have ancient disappear effects.
    /// The body (0x7101230e18) has not been decompiled yet; only its signature is known.
    void emitDisappearAncientEffect();

    /// Stops the SLink sounds that are paused or virtualized.
    void stopSLinkSounds();

    /* 0x00 */ gsys::Model* mModel{};
    /* 0x08 */ act::Actor* mActor{};
    /* 0x10 */ u8 _10[0x30];
    /* 0x40 */ f32 mVeloClampThreshold{};
    /* 0x44 */ f32 mVeloRollClampThreshold{};
    /* 0x48 */ xlink2::UserInstanceELink* mELinkUserInstance{};
    /* 0x50 */ xlink2::UserInstanceSLink* mSLinkUserInstance{};
    /* 0x58 */ ActorXLinkUser* mXLinkUser{};
    /* 0x60 */ const char** mActionSlotNames{};
    /* 0x68 */ PropertyTable* mPropertyTable{};
    /// The number of action slot names of each kind (AS, Skl and Mat).
    /* 0x70 */ s8 mNumActionSlotNames[3]{};
    /// Bit mask of the reasons why the actor's effects are asleep.
    /* 0x73 */ sead::BitFlag8 mSleepMask;
    /// The current action frame; also passed to xlink2 when the actor's action changes.
    /* 0x74 */ f32 mActionFrame{};
    /// The XLink frame time the current action started at.
    /* 0x78 */ f32 mFrameOrigin{};
    /* 0x7c */ u8 _7c[4];
    /* 0x80 */ void** _80{};
    /* 0x88 */ s32* _88{};
    /* 0x90 */ s32* _90{};
    /* 0x98 */ snd::ResourceList* mSLinkAssetInfoReader{};
    /* 0xa0 */ FootStepProc* mFootStepProc{};
    /// The actor's NPC voice; only actors with a UMii (NPC) model have one.
    /* 0xa8 */ snd::ActorVoice* mVoice{};
    /* 0xb0 */ void* _b0{};
    /* 0xb8 */ s32 _b8{};
    /* 0xbc */ s32 _bc{};
    /* 0xc0 */ s32 _c0{-1};
    /* 0xc4 */ f32 _c4{-1.0f};
    /* 0xc8 */ f32 _c8{};
    /// Flags that control the actor's effects.
    /* 0xcc */ u32 mFlags{u32(Flag::Disabled) | u32(Flag::IndoorOcclusion) |
                          u32(Flag::SyncedWithWearer) | u32(Flag::Unknown3)};
    /// The XLink actor category (0 = normal, 1 = pre-actor, 2 = clustered renderer, 3 = event
    /// actor).
    /* 0xd0 */ s32 mCategory{};
    /* 0xd4 */ s32 _d4{2};
    /* 0xd8 */ f32 _d8{};
    /* 0xdc */ s32 _dc{-1};
    /* 0xe0 */ s32 _e0{-1};
    /* 0xe4 */ f32 _e4{};
    /* 0xe8 */ f32 _e8{};
    /* 0xec */ f32 _ec{};
    /// The particle accessor that the ELink user instance uses to look up emitter sets.
    /* 0xf0 */ xlink2::PtclResourceAccessorELink mPtclResourceAccessor;
    /* 0xf8 */ s32 _f8{-1};
    /* 0xfc */ u8 _fc[4];
    /* 0x100 */ sead::ListNode mListNode;
};
KSYS_CHECK_SIZE_NX150(ActorEffects, 0x110);

}  // namespace ksys::xlink
