#pragma once

#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/actDynamicActor.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
class WeaponBase;
}  // namespace ksys::act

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

    ksys::act::ActorWeapons* getWeapons() override;

    /// Resets the link to the weapon actor equipped in the given slot.
    void resetEquippedWeaponLink(s32 slot);

    /// Releases the weapon in the given slot.
    /// The body (0x7100007b20) has not been decompiled yet; only its signature is known.
    void releaseWeapon(s32 slot);

    /// Drops the weapon equipped in @a index at @a pos.
    /// The meaning of the other arguments is not known yet; they are forwarded to
    /// ActorWeapons::dropWeapon. The body (0x7100007870) has not been decompiled yet.
    void dropWeapon(s32 index, const sead::Vector3f* pos, bool a, bool b, void* c, bool d);

    /// Requests that the weapon in @a slot is dropped onto the porch at @a pos.
    /// The type of @a a and the body (0x7100007adc) are not known yet; only the signature is.
    bool requestPorchDrop(s32 slot, const sead::Vector3f& pos, void* a);

    /// Recomputes the links of the actors held by this actor's weapons.
    void fixupLinkedActorArray(sead::Buffer<ksys::act::Actor*>& actors) override;

    // The virtuals below are declared in vtable order because subclasses override them and the
    // slots have to line up with the original binary.

    /// Returns whether every equipped weapon is prepared.
    virtual bool isEquippedWeaponPreparedMaybe();
    /// Equips @a weapon in the given slot.
    virtual bool equipWeapon(s32 slot, ksys::act::WeaponBase* weapon, bool a, bool b);
    /// Writes the name of the arrow the actor shoots into @a out; returns whether one was found.
    virtual bool getArrowName(sead::BufferedSafeString* out) const;
    /// Returns whether the actor is currently blocking with its shield.
    virtual bool isGuard();
    /// Returns whether the actor just blocked an attack (a parry).
    virtual bool isGuardJust();
    /// Returns the base attack power of the actor.
    virtual s32 getBaseAtkPower();
    /// Returns whether the actor uses the horse rider parameters.
    virtual bool usesHorseRiderParams() const;
    /// Returns whether any equipped weapon has attack information.
    virtual bool hasAnyWeaponAttackInfo();
    /// Returns whether any equipped weapon is guarding.
    virtual bool isAnyWeaponGuarding();
    /// Returns whether any equipped weapon just guarded.
    virtual bool isAnyWeaponGuardJust();
    /// Returns whether the actor has a watchdog weapon equipped.
    virtual bool hasWatchmanEquipWeapon();
    /// Equips the actor with its initial weapons.
    virtual bool createInitialWeapons();
    /// Returns the name of the equipment item parameter of the given slot, or null if there is
    /// no such parameter.
    virtual const char* getEquipItemParamName(s32 slot) const;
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
