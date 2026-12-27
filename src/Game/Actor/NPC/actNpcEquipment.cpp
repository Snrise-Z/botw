#include "Game/Actor/NPC/actNpc.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::act {

bool NPC::isAnyEquippedWeaponFading() {
    for (s32 slot = 0; slot < mWeapons.getNumSlots(); ++slot) {
        if (auto* weapon = getWeapons()->getEquippedWeapon(slot)) {
            const f32 opacity = weapon->getModelOpacity();
            if (opacity > 0.0f && opacity < 1.0f)
                return true;
        }
    }
    return false;
}

bool NPC::areAllEquippedWeaponsSpecialJobType() {
    bool found = false;
    for (s32 slot = 0; slot < mWeapons.getNumSlots(); ++slot) {
        ksys::act::ActorLinkConstDataAccess accessor;
        auto& link = getWeapons()->getProcLink(slot);
        if (link.hasProc()) {
            ksys::act::acquireActor(&link, &accessor);
            if (!ksys::act::acc::hasSpecialJobTypeOverride(accessor, ksys::act::JobType::Calc1))
                return false;
            found = true;
        }
    }
    return found;
}

void NPC::setEquippedWeaponsJobsPaused(bool paused) {
    for (s32 slot = 0; slot < mWeapons.getNumSlots(); ++slot) {
        if (auto* weapon = getWeapons()->getEquippedWeapon(slot))
            weapon->setJobsPaused(paused, true);
    }
}

void NPC::syncEquippedWeaponsPhysicsFromMtx() {
    for (s32 slot = 0; slot < mWeapons.getNumSlots(); ++slot) {
        if (auto* weapon = getWeapons()->getEquippedWeapon(slot)) {
            auto* bind = weapon->getModelBindInfo();
            if (bind)
                bind->setAccessingProcOverride(this);
            weapon->syncPhysicsFromMtx();
            if (bind)
                bind->setAccessingProcOverride(nullptr);
        }
    }
}

void NPC::updateEquippedWeaponMatrices() {
    for (s32 slot = 0; slot < mWeapons.getNumSlots(); ++slot) {
        ksys::act::ActorLinkConstDataAccess accessor;
        auto& link = getWeapons()->getProcLink(slot);
        if (link.hasProc()) {
            ksys::act::acquireActor(&link, &accessor);
            ksys::act::acc::updateWeaponModelMatrix(accessor, this, true);
        }
    }
}

bool NPC::equipWeapon(s32 slot, ksys::act::WeaponBase* weapon, bool delegate_damage,
                      bool drop_pending) {
    return getWeapons()->equipWeapon(slot, weapon, delegate_damage, drop_pending);
}

bool NPC::dropWeapon(s32 slot, const sead::Vector3f* pos, bool spins, bool from_hand,
                     void* drop_params, bool flag) {
    return getWeapons()->dropWeapon(slot, pos, spins, from_hand, drop_params, flag);
}

bool NPC::dropAllWeapons(const sead::Vector3f* pos, bool spins, bool from_hand, void* drop_params,
                         bool flag) {
    return getWeapons()->dropAllWeapons(pos, spins, from_hand, drop_params, flag);
}

void NPC::requestEquippedWeaponAction(s32 slot, const Weapon::ActionRequest& request) {
    if (auto* weapon = sead::DynamicCast<Weapon>(getWeapons()->getEquippedWeapon(slot)))
        weapon->setActionRequest(request);
}

void NPC::forwardEventJoinRequest(void* request) {
    mWeapons.forwardEventJoinRequest(request);
    if (mFlags & cFlagRideActorAttached)
        mRideInfo.forwardEventJoinRequestToRideActor(request);
}

bool NPC::hasEquippedShield() {
    for (s32 slot = 0; slot < mWeapons.getNumSlots(); ++slot) {
        ksys::act::ActorLinkConstDataAccess accessor;
        auto& link = mWeapons.getProcLink(slot);
        if (link.hasProc())
            ksys::act::acquireActor(&link, &accessor);
        if (Weapon::isShield(accessor))
            return true;
    }
    return false;
}

bool NPC::isHoldingShield() {
    return (mFlags & (1 << 2)) && !ai::isWeaponHolsteredMaybe(this, 0) && hasEquippedShield();
}

}  // namespace uking::act
