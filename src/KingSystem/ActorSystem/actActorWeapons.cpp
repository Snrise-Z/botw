#include "KingSystem/ActorSystem/actActorWeapons.h"
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcAccessor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"

namespace ksys::act {

ActorWeapons::ActorWeapons(Actor* actor) : mOwner(actor) {}

ActorWeapons::~ActorWeapons() = default;

WeaponBase* ActorWeapons::getEquippedWeapon(s32 index) const {
    const s32 slot = static_cast<u32>(index) < cNumSlots ? index : 0;

    auto* weapon = sead::DynamicCast<WeaponBase>(mLinks[slot].mLink.getProc(nullptr, nullptr));
    if (!weapon || !weapon->isCalc())
        return nullptr;

    return weapon;
}

// NON_MATCHING: register allocation only. This build keeps the computed address of the slot's
// base proc link in a register across the calls, while the original keeps the slot index alive
// and recomputes that address afterwards.
bool ActorWeapons::equipWeapon(s32 index, WeaponBase* weapon, bool a, bool b) {
    if (!weapon)
        return false;

    if (!weapon->equip(index, mOwner, mOwner->getGrabSlotNode(index).cstr(),
                       mOwner->getGrabSlotPodNode(index).cstr(), a, b))
        return false;

    const s32 slot = static_cast<u32>(index) < cNumSlots ? index : 0;

    // Mirrors the inlined resetWeaponBaseProcLink(): re-fetch and validate the proc that was
    // already equipped, then unequip it and reset its link.
    auto* oldWeapon = sead::DynamicCast<WeaponBase>(mLinks[slot].mLink.getProc(nullptr, nullptr));
    if (oldWeapon && oldWeapon->isCalc()) {
        oldWeapon = sead::DynamicCast<WeaponBase>(mLinks[slot].mLink.getProc(nullptr, nullptr));
        if (oldWeapon && oldWeapon->isCalc()) {
            oldWeapon->unequip();
            mLinks[slot].mLink.reset();
        }
    }

    mLinks[slot].mLink.acquire(weapon, false);

    ActorLinkConstDataAccess accessor;
    accessor.acquire(weapon);
    accessor.notifyParentActorMaybe(mOwner);

    return true;
}

// NON_MATCHING: register allocation only. This build keeps the computed address of the slot's
// base proc link in a register across the call to drop, while the original keeps the slot index
// alive and recomputes that address afterwards.
bool ActorWeapons::dropWeapon(s32 index, const sead::Vector3f* pos, bool a, bool b, void* c,
                              bool d) {
    const s32 slot = static_cast<u32>(index) < cNumSlots ? index : 0;

    auto* weapon = sead::DynamicCast<WeaponBase>(mLinks[slot].mLink.getProc(nullptr, nullptr));
    if (weapon && weapon->isCalc()) {
        weapon->drop(pos, a, b, c, d);
        mLinks[slot].mLink.reset();
    }

    return true;
}

void ActorWeapons::resetBaseProcLinkForActor(Actor* actor) {
    if (!actor)
        return;

    if (!BaseProcMgr::instance()->isAccessingProcSafe(mOwner, nullptr))
        return;

    s32 slot = -1;
    for (s32 i = 0; i < cNumSlots; ++i) {
        if (mLinks[i].mLink.hasProcById(actor)) {
            slot = i;
            break;
        }
    }

    if (slot >= 0)
        mLinks[slot].mLink.reset();
}

void ActorWeapons::sleep(BaseProc::SleepWakeReason reason) {
    for (s32 i = 0; i < cNumSlots; ++i) {
        ActorLinkConstDataAccess accessor;
        acquireActor(&mLinks[i].mLink, &accessor);
        accessor.sleep(reason);
    }
}

void ActorWeapons::wakeUp(BaseProc::SleepWakeReason reason) {
    for (s32 i = 0; i < cNumSlots; ++i) {
        ActorLinkConstDataAccess accessor;
        acquireActor(&mLinks[i].mLink, &accessor);
        accessor.wakeUp(reason);
    }
}

}  // namespace ksys::act
