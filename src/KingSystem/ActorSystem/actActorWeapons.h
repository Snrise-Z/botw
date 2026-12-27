#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAttackActionEvent.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {
class OnUiActorMgr;
}

namespace sead {
class Heap;
}

namespace ksys::act {

class Actor;
class ActorLinkConstDataAccess;
class InstParamPack;
class WeaponBase;

/// @return whether @a actor is the "PauseMenuPlayer" actor.
bool isPauseMenuPlayer(const Actor* actor);

/// @return whether the actor held by @a accessor is a weapon that is held by something.
bool isActorHoldingWeaponMaybe(const ActorLinkConstDataAccess& accessor);

/// Manages the weapons of an actor.
class ActorWeapons {
    friend class uking::OnUiActorMgr;

public:
    explicit ActorWeapons(Actor* actor);
    ~ActorWeapons();

    /// Returns the weapon equipped in `index`, if it is a usable weapon.
    WeaponBase* getEquippedWeapon(s32 index) const;

    /// Returns the number of weapon slots an actor has.
    s32 getNumSlots() const { return cNumSlots; }

    /// Returns whether the weapon in the given slot is currently active.
    bool isWeaponActive(s32 index) const { return mLinks[index].mIsActive; }

    /// Returns the link to the weapon actor in the given slot.
    BaseProcLink& getProcLink(s32 index) {
        const s32 slot = static_cast<u32>(index) < cNumSlots ? index : 0;
        return mLinks[slot].mLink;
    }

    /// Sets whether the weapon actor in slot @a index is active.
    void setSlotActive(s32 index, bool isActive) { mLinks[index].mIsActive = isActive; }

    /// Creates a weapon actor with the given name at the owner's weapon node and equips it in the
    /// given slot.
    virtual bool createAndEquipWeapon(s32 index, const char* name, sead::Heap* heap,
                                      bool sleepAfterInit, bool noDisplay, InstParamPack* params);

    /// Equips `weapon` in the given slot.
    /// The meaning of @a a and @a b is not known yet; every decompiled caller passes false.
    virtual bool equipWeapon(s32 index, WeaponBase* weapon, bool a, bool b);

    /// Equips the already-created weapon @a weapon in the given slot.
    virtual bool equipCreatedWeapon(s32 index, WeaponBase* weapon);

    /// Updates the life and broken state of every equipped weapon whose parent is this actor.
    virtual void updateWeaponsLife();

    /// Drops the weapon in the given slot at `pos`.
    /// The meaning of @a a, @a b, @a c and @a d is not known yet; every decompiled caller
    /// passes false or null.
    bool dropWeapon(s32 index, const sead::Vector3f* pos, bool a, bool b, void* c, bool d);

    /// Drops each equipped weapon and resets its link (0x7100efc3d4).
    bool dropAllWeapons(const sead::Vector3f* pos, bool spins, bool from_hand, void* drop_params,
                        bool flag);

    /// Forwards an event join request to the equipped weapons (0x7100efd458).
    void forwardEventJoinRequest(void* request);

    /// Resets any weapon link in this actor's weapon list that points to `actor`.
    void resetBaseProcLinkForActor(Actor* actor);

    void sleep(BaseProc::SleepWakeReason reason);
    void wakeUp(BaseProc::SleepWakeReason reason);

    /// Deletes the actor of every weapon slot.
    void deleteAllWeapons(BaseProc::DeleteReason reason);

    /// Selects the attack action event of the weapon in slot @a weapon_idx from the owner's
    /// action script list and writes its name into @a out, taking @a side_index into account when
    /// it is not -1 (see getNeckSideIndexMatch).
    /// The body (0x7100efcfe4) has not been decompiled yet; only its signature is known.
    void forestGiantStuff(AttackActionEvent* out, s32 weapon_idx, s32 side_index);

private:
    /// The number of weapon slots an actor has.
    static constexpr s32 cNumSlots = 6;

    struct WeaponSlot {
        BaseProcLink mLink;
        /// Whether the weapon actor in this slot is currently active.
        bool mIsActive = false;
    };

    sead::SafeArray<WeaponSlot, cNumSlots> mLinks;
    Actor* mOwner;
};
KSYS_CHECK_SIZE_NX150(ActorWeapons, 0xa0);

}  // namespace ksys::act
