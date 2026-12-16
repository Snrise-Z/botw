#include "Game/Actor/Action/actionAreaActorObserveByGroup.h"

#include "Game/Actor/actBullet.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

AreaActorObserveByGroup::AreaActorObserveByGroup(const InitArg& arg) : AreaActorObserve(arg) {}

AreaActorObserveByGroup::~AreaActorObserveByGroup() = default;

void AreaActorObserveByGroup::applyParams() {
    const s32 group = *mActorGroupForObserveTag_m;
    if (group != mGroupIndex)
        mGroupIndex = group;
}

bool AreaActorObserveByGroup::init_(sead::Heap* heap) {
    mGroupPredicates[0].bind(this, &AreaActorObserveByGroup::isArrow);
    mGroupPredicates[1].bind(this, &AreaActorObserveByGroup::isWeapon);
    mGroupPredicates[2].bind(this, &AreaActorObserveByGroup::isChemicalStateFlag3);
    mGroupPredicates[3].bind(this, &AreaActorObserveByGroup::isIdleRideableAnimalMaybe);
    mGroupPredicates[4].bind(this, &AreaActorObserveByGroup::isUnheldFlyingArrow);

    mGroupIndex = *mActorGroupForObserveTag_m;
    return AreaActorObserve::init_(heap);
}

void AreaActorObserveByGroup::loadMapUnitParams() {
    getMapUnitParam(&mActorGroupForObserveTag_m, "ActorGroupForObserveTag");
}

bool AreaActorObserveByGroup::isArrow(ksys::act::ActorLinkConstDataAccess* accessor) {
    return accessor->hasTag(0x19f6c13a);
}

bool AreaActorObserveByGroup::isWeapon(ksys::act::ActorLinkConstDataAccess* accessor) {
    return accessor->isWeaponProfile();
}

bool AreaActorObserveByGroup::isChemicalStateFlag3(ksys::act::ActorLinkConstDataAccess* accessor) {
    return accessor->isChemicalStateFlag3Set();
}

// NON_MATCHING: the compiler sinks the zero-initialisation of the boolean result into the shared
// failure path and reuses the shift temporary for it; the logic is identical.
bool AreaActorObserveByGroup::isIdleRideableAnimalMaybe(
    ksys::act::ActorLinkConstDataAccess* accessor) {
    auto* rideable = ksys::act::acc::getHorseOptions(*accessor);
    if (!rideable)
        return false;

    const u32 animal_type = rideable->getProcLink().getRiddenAnimalType();
    if (animal_type > 6)
        return false;

    if (((1 << animal_type) & 0x5a) == 0)
        return false;

    if (rideable->getProcLink().mAppliedRideState != 1)
        return false;

    return !rideable->getProcLink().isActiveHorse();
}

bool AreaActorObserveByGroup::isUnheldFlyingArrow(ksys::act::ActorLinkConstDataAccess* accessor) {
    ksys::act::ActorLinkConstDataAccess bullet;
    bullet.acquireActor(*accessor);

    if (uking::act::Bullet::isHold(bullet))
        return false;

    return uking::act::Bullet::isFittingOrShootingArrow(bullet);
}

bool AreaActorObserveByGroup::isObserveTarget(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (static_cast<u32>(mGroupIndex) > 4)
        return false;

    return mGroupPredicates[mGroupIndex](accessor);
}

// NON_MATCHING: the function itself matches, but the compiler-generated non-virtual thunk keeps
// the actor-observer subobject pointer and accesses the group index through the subobject-relative
// offset instead of converting back to the outer object first; the logic is identical.
bool AreaActorObserveByGroup::shouldIgnoreBody(const void* body) {
    if (body && mGroupIndex == 4) {
        const sead::SafeString body_name =
            static_cast<const ksys::phys::RigidBody*>(body)->getHkBodyName();
        if (body_name != "SensorForArea")
            return true;
    }

    return ActorObserver::shouldIgnoreBody(body);
}

}  // namespace uking::action
