#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {
class OnUiActorMgr;
}

namespace ksys::act {

class Actor;
class ActorLinkConstDataAccess;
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

    /// Returns whether the weapon in the given slot is currently active.
    bool isWeaponActive(s32 index) const { return mLinks[index].mIsActive; }

    /// Sets whether the weapon actor in slot @a index is active.
    void setSlotActive(s32 index, bool is_active) { mLinks[index].mIsActive = is_active; }

    /// Creates a weapon with the given name and equips it in the given slot.
    virtual bool m0(s32 index, const char* name, const sead::Matrix34f& mtx, bool a, bool b);

    /// Equips `weapon` in the given slot.
    virtual bool equipWeapon(s32 index, WeaponBase* weapon, bool a, bool b);

    /// Unequips `weapon` from the given slot.
    virtual void m2(s32 index, WeaponBase* weapon);

    /// Resets the links of all equipped weapons that are no longer valid.
    virtual void m3();

    /// Drops the weapon in the given slot at `pos`.
    bool dropWeapon(s32 index, const sead::Vector3f* pos, bool a, bool b, void* c, bool d);

    /// Resets any weapon link in this actor's weapon list that points to `actor`.
    void resetBaseProcLinkForActor(Actor* actor);

    void sleep(BaseProc::SleepWakeReason reason);
    void wakeUp(BaseProc::SleepWakeReason reason);

    /// Deletes the actor of every weapon slot.
    void deleteAllWeapons(BaseProc::DeleteReason reason);

private:
    struct WeaponSlot {
        BaseProcLink mLink;
        /// Whether the weapon actor in this slot is currently active.
        bool mIsActive = false;
    };

    sead::SafeArray<WeaponSlot, 6> mLinks;
    Actor* mOwner;
};
KSYS_CHECK_SIZE_NX150(ActorWeapons, 0xa0);

}  // namespace ksys::act
