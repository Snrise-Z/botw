#pragma once

#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>

#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actSiteBossChildActors.h"
#include "Game/Actor/actSiteBossTalkHint.h"
#include "KingSystem/Event/evtResidentEvent.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProc;
}  // namespace ksys::act

namespace uking::act {

/// One of the four Divine Beast bosses or one of the bosses faced in the sword trials.
// NON_MATCHING: the RTTI check helper is referenced by its own symbol rather than the original's
// address; the runtime type check itself is identical.
class SiteBoss : public Enemy {
    SEAD_RTTI_OVERRIDE(SiteBoss, Enemy)

public:
    /// Plays the HP demo if the boss's life is at or below @a hp_rate of its maximum life.
    /// @a demo_name is the event name; @a normal_entry and @a at_down_entry are the entry
    /// points used while the boss is standing and while it is knocked down, respectively.
    /// The bool argument is unused by the original.
    bool playHPDemoIfNeeded(const sead::SafeString& demo_name, const sead::SafeString& normal_entry,
                            const sead::SafeString& at_down_entry, bool, f32 hp_rate);

    /// Loads the HP demo events the first time this is called.
    void playHPDemoIfNeededInitEvents(const sead::SafeString& demo_name,
                                      const sead::SafeString& normal_entry,
                                      const sead::SafeString& at_down_entry);

    /// Emits the sword's and shield's electric ELink effects according to the weapon's
    /// chemical effect flags.
    void emitElecELinks();
    /// Fades out the shield's light ELink effect.
    void fadeLightShieldELink();
    /// Emits the shield's light ELink effect if it is not already playing.
    void emitLightShieldELink();
    /// Emits the sword's electric SLink effect if it is not already playing.
    void emitElecSwordSLink();
    /// Fades out the sword's electric SLink effect.
    void fadeElecSwordSLink();

    /// Enables or disables the boss weapon's chemical effect and updates the weapon.
    /// The body (0x71002d1f34) has not been decompiled yet; only its signature is known.
    void setWeaponChemicalEnabled(bool enabled);
    /// Enables or disables the boss shield's chemical effect.
    /// The body (0x71002d1f54) has not been decompiled yet; only its signature is known.
    void setShieldChemicalActive(bool enabled);

    /// Puts the child device actors and every child actor that is not a site boss part to sleep.
    void sleepNonPartsChildActors();
    /// Requests the deletion of the site boss parts and of the child device actors.
    void deletePartsChildActors();

    /// Sends the 0x0800002F message from @a sender to the parts actors linked to @a boss.
    static void sendMessageToLinkedActors(SiteBoss* boss, ksys::act::Actor* sender);
    /// Sends the 0x08000030 message from @a sender to the parts actors linked to @a boss that are
    /// currently being calculated.
    static void sendMessageToLinkedCalcActors(SiteBoss* boss, ksys::act::Actor* sender);
    /// Places the parts actor named @a name at the boss's position and attaches it to @a parent
    /// if it is asleep.
    static void placeAndAttachPartsActor(SiteBoss* boss, ksys::act::BaseProc* parent,
                                         const sead::SafeString& name);
    /// Sends the 0x08000004 message to the parts actor named @a name.
    static void sendMsgToPartsActor(SiteBoss* boss, const sead::SafeString& name);
    /// Puts the parts actor named @a name to sleep.
    static void sleepPartsActor(SiteBoss* boss, const sead::SafeString& name);
    /// Returns whether @a actor is a site boss whose parts actor named @a name is being
    /// calculated.
    static bool isPartsActorCalc(ksys::act::Actor* actor, const sead::SafeString& name);

    /// Unloads the HP demo events if they are loaded.
    void unloadResidentEvents();

    /// Stops the electric shock effect currently playing on the boss's damage status. Not
    /// decompiled yet; its body (0x71002d28bc) is laid out between the other SiteBoss methods.
    void stopElectricShockEffect();
    /// Disables further electric shock damage on the boss's damage status.
    /// The body (0x71002d3944) has not been decompiled yet; only its signature is known.
    void disableElectricShockDamage();
    /// Enables electric shock damage on the boss's damage status again.
    /// The body (0x71002d39d8) has not been decompiled yet; only its signature is known.
    void enableElectricShockDamage();

private:
    /// The remaining members of the class are not modelled yet.
    /* 0x14c8 */ u8 _14c8[0x14d8 - 0x14c8];

public:
    /// The position the boss's normal warp uses as its home position instead of the actor's
    /// placement home position.
    /* 0x14d8 */ sead::Vector3f mHomePos;

private:
    /* 0x14e4 */ u8 _14e4[0x14f8 - 0x14e4];

public:
    /// State flags set by the site boss AIs. Bit 2 makes the sword boss fade out the shield's
    /// light ELink effect instead of emitting it, bit 4 is the weapon chemical flag, bit 6 is set
    /// together with the weapon chemical flag, bit 9 is set while the boss is knocked down,
    /// bit 13 is cleared when the HP demo starts and bit 27 prevents the HP demo from playing.
    /* 0x14f8 */ sead::BitFlag16 mStateFlags;

private:
    /* 0x14fa */ u8 _14fa[0x1518 - 0x14fa];

public:
    /// The number of hits the boss has taken at its weak points since the last blow-off; it is
    /// reset to 0 when the boss recovers from being blown off and when it finishes a warp. The
    /// name is inferred from the surrounding weak point parameters.
    /* 0x1518 */ u32 mWeakPointHitCount{};

private:
    /* 0x151c */ u8 _151c[0x1534 - 0x151c];

public:
    /// How the strength of the boss is scaled. If the value (ignoring the two lowest bits) is 4
    /// or 8, the HP and attack power scaling count 3 or 4 defeated Divine Beasts respectively;
    /// for any other value the scaling uses the number returned by
    /// uking::act::getNumberOfDeadBlights(). What the two lowest bits and the other values mean
    /// is not known yet.
    /* 0x1534 */ u32 mStrengthScaleType{};

    /// The life value the HP demo was last played at, or the maximum life if it has not been
    /// played yet.
    /* 0x1538 */ s32 mLastHpDemoLife{};

private:
    /* 0x153c */ u8 _153c[0x1558 - 0x153c];

public:
    /// State flags used by the site boss AIs. Bits 0 and 4 control the weapon's chemical effect,
    /// bit 5 the shield's. Bit 6 is set once the HP demo has started, bits 7 and 8 once it has
    /// been played, bit 18 is cleared while the sword boss is in its tornado state and bit 25
    /// once the HP demo events have been loaded.
    /* 0x1558 */ sead::BitFlag32 mFlags;

    /// The child device actors spawned by the boss.
    /* 0x1560 */ uking::SiteBossChildActors mChildActors;

private:
    /* 0x2318 */ u8 _2318[0x2338 - 0x2318];

public:
    /// ELink handle of the sword's electric effect.
    /* 0x2338 */ xlink2::HandleELink mElecSwordELink;
    /// ELink handle of the shield's electric effect.
    /* 0x2348 */ xlink2::HandleELink mElecShieldELink;
    /// ELink handle of the shield's light effect.
    /* 0x2358 */ xlink2::HandleELink mLightShieldELink;
    /// SLink handle of the sword's electric effect.
    /* 0x2368 */ xlink2::HandleSLink mElecSwordSLink;

    /// State shared between the spear AIs and actions of the spear-wielding site boss.
    struct SpearState {
        /// Bits of mFlags.
        enum class Flag : u8 {
            /// Set while the boss is throwing or swinging its spear.
            IsSpearInUse = 1,
        };

        /// Whether mSavedFlags holds a backup of mFlags.
        /* 0x00 */ bool mAreFlagsSaved{};
        /// Whether the spear values that follow hold a backup of the current values.
        /* 0x01 */ bool mAreValuesSaved{};
        /// Flags shared by the spear AIs and actions of the boss.
        /* 0x02 */ u8 mFlags{};
        /// Backup of mFlags, taken by the first AI or action that sets a flag and restored when
        /// that AI or action leaves.
        /* 0x03 */ u8 mSavedFlags{};
        /* 0x04 */ f32 mTargetOffsetLowAtRotate{};
        /* 0x08 */ f32 mSavedTargetOffsetLowAtRotate{};
        /* 0x0c */ f32 mTargetOffsetHighAtRotate{};
        /* 0x10 */ f32 mSavedTargetOffsetHighAtRotate{};
    };
    /* 0x2378 */ SpearState mSpearState{};

    /// The talk hint balloon shown while the player is near the boss.
    /* 0x2390 */ SiteBossTalkHint mTalkHint;

    /// The HP demo played while the boss is standing.
    /* 0x25e8 */ ksys::evt::ResidentEvent mHpDemoNormalEvent;
    /// The HP demo played while the boss is knocked down.
    /* 0x27b8 */ ksys::evt::ResidentEvent mHpDemoAtDownEvent;
};
KSYS_CHECK_SIZE_NX150(SiteBoss, 0x2988);

}  // namespace uking::act
