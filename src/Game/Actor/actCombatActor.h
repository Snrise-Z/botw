#pragma once

#include "Game/Actor/actDynamicActor.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

/// Combat actor.
/// TODO: incomplete. Only the static helpers needed so far are declared, and the class's
/// members are not modelled yet.
class CombatActor : public DynamicActor {
    SEAD_RTTI_OVERRIDE(CombatActor, DynamicActor)
public:
    /// Returns whether the actor accessed by @a accessor is a combat actor.
    static bool isCombatActor(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns the angle within which the actor accessed by @a accessor can guard attacks.
    static f32 getGuardableAngle(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the actor accessed by @a accessor is guarding.
    static bool isGuard(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the actor accessed by @a accessor just guarded (a parry).
    static bool isGuardJust(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns the mirror level of the actor accessed by @a accessor (used by reflected beams).
    static s32 getMirrorLevel(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Resets the link to the weapon actor equipped in the given slot.
    void resetEquippedWeaponLink(s32 slot);

    /// Drops the weapon equipped in @a index at @a pos.
    /// The meaning of the other arguments is not known yet; they are forwarded to
    /// ActorWeapons::dropWeapon. The body (0x7100007870) has not been decompiled yet.
    void dropWeapon(s32 index, const sead::Vector3f* pos, bool a, bool b, void* c, bool d);

    /// Recomputes the links of the actors held by this actor's weapons.
    virtual void fixupLinkedActorArray();
    /// Returns whether every equipped weapon is prepared.
    virtual bool isEquippedWeaponPreparedMaybe();
    /// Returns the base attack power of the actor.
    virtual s32 getBaseAtkPower();
    /// Returns whether any equipped weapon has attack information.
    virtual bool hasAnyWeaponAttackInfo();
    /// Returns whether any equipped weapon is guarding.
    virtual bool isAnyWeaponGuarding();
    /// Returns whether any equipped weapon just guarded.
    virtual bool isAnyWeaponGuardJust();
    /// Returns whether the actor has a watchdog weapon equipped.
    virtual bool hasWatchmanEquipWeapon();
    /// Updates the damage of every equipped weapon.
    virtual void updateWeaponsDamage();

    /// Prepares the combat actor for deletion; returns false if the actor cannot be deleted yet.
    /// The body (0x71000080fc) has not been decompiled yet.
    bool startPreparingForPreDelete_() override;

private:
    /// CombatActor's own members are not modelled yet; only the size of the class is needed so
    /// that the members of derived classes end up at the right offsets.
    /* 0xb90 */ u8 _b90[0xa0];
};
KSYS_CHECK_SIZE_NX150(CombatActor, 0xc30);

}  // namespace uking::act
