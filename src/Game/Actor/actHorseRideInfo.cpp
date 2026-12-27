#include "Game/Actor/actHorseRideInfo.h"

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::act {

HorseRideInfo::~HorseRideInfo() = default;

bool HorseRideInfo::rideActor(ksys::act::Actor* actor) {
    if (!actor)
        return false;

    ksys::act::ActorLinkConstDataAccess access(actor);

    bool result = false;
    if (tryAttachToRideActor(&access, mRiddenActorLink.hasProcById(actor))) {
        mRiddenActorLink.acquire(actor, false);
        result = true;
    }
    return result;
}

bool HorseRideInfo::rideActorByLink(ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess access;

    bool result = false;
    if (ksys::act::acquireActor(link, &access)) {
        if (tryAttachToRideActor(&access, mRiddenActorLink == *link)) {
            mRiddenActorLink = *link;
            result = true;
        }
    }
    return result;
}

bool HorseRideInfo::tryAttachToRideActor(ksys::act::ActorLinkConstDataAccess* access,
                                         bool already_riding) {
    // Refreshes the accessor's state as a side effect; the result is not used here.
    access->isStateCalc();
    if (!access->hasProc())
        return false;
    if (!onRide(access))
        return false;

    mRideState = (mRideState & 0xffcc) | 1;
    if (already_riding)
        return true;

    access->setThisActorAsParent(mOwner, false);

    if (ksys::phys::CharacterController* controller = mOwner->getCharacterController())
        controller->setMotionType(ksys::act::MotionType::Hover);

    if (ksys::phys::InstanceSet* physics = mOwner->getPhysics())
        physics->assignSystemGroupHandler(ksys::act::acc::getSystemGroupHandler(*access, 0));

    if (ksys::phys::NavMeshCharacter* navmesh = mOwner->getNavMeshCharacter()) {
        mHavokAI = navmesh->mHavokAI;
        if (mHavokAI)
            mHavokAI->resetSearchResultAndRegisterCharacter(navmesh);
    }

    mMountNavMeshCharacter = access->getNavMeshCharacter();
    return true;
}

void HorseRideInfo::unride() {
    onUnride();

    ksys::act::Actor* ride_actor =
        sead::DynamicCast<ksys::act::Actor>(mRiddenActorLink.getProc(nullptr, mOwner));
    if (ride_actor) {
        if (uking::act::Rideable::ProcLink* link = ride_actor->getRiderLink()) {
            link->setRideState(0);
            link->setRider(nullptr);
        }
    }

    if (mOwner->getConnectedCalcParent() ==
        sead::DynamicCast<ksys::act::Actor>(mRiddenActorLink.getProc(nullptr, mOwner)))
        mOwner->resetConnectedCalcParent(false);

    mRiddenActorLink.reset();
    mRideState &= 0xfffe;

    if (ksys::phys::CharacterController* controller = mOwner->getCharacterController()) {
        controller->setMotionType(ksys::act::MotionType::InAir);
        controller->setVelocity(sead::Vector3f::zero);
        controller->setAngularVelocity(sead::Vector3f::zero);
    }

    if (ksys::phys::InstanceSet* physics = mOwner->getPhysics()) {
        // The ride state is read as a whole with a volatile access, matching the original.
        if ((*reinterpret_cast<volatile const u16*>(&mRideState) & 0x10) == 0)
            physics->assignSystemGroupHandler(physics->getSystemGroupHandler(0));
    }

    if (mHavokAI) {
        if (ksys::phys::NavMeshCharacter* navmesh = mOwner->getNavMeshCharacter())
            mHavokAI->registerCharacter(navmesh);
    }

    mMountNavMeshCharacter = nullptr;
}

bool HorseRideInfo::initRideInfo() {
    init();
    mRideState = 0;
    mRiddenActorLink.reset();
    return true;
}

void HorseRideInfo::reset() {
    stopRotation();
    mRideState = 0;
    mRiddenActorLink.reset();
}

void HorseRideInfo::preCalc() {
    if (mRiddenActorLink.hasProc()) {
        if ((mRideState & 2) == 0 && !mRiddenActorLink.isAccessingSpecifiedProcUnsafe(mOwner)) {
            ksys::act::Actor* ride_actor =
                sead::DynamicCast<ksys::act::Actor>(mRiddenActorLink.getProc(nullptr, mOwner));
            if (ride_actor) {
                if (uking::act::Rideable::ProcLink* link = ride_actor->getRiderLink()) {
                    link->setRider(mOwner);
                    mRideState |= 2;
                }
            }
        }

        if (ksys::phys::NavMeshCharacter* navmesh = mOwner->getNavMeshCharacter()) {
            if (ksys::phys::HavokAI* havok_ai = navmesh->mHavokAI) {
                mHavokAI = havok_ai;
                havok_ai->resetSearchResultAndRegisterCharacter(navmesh);
            }
        }
    } else {
        if (mRideState & 1) {
            mRideState &= 0xffcf;
            unride();
        }

        if (mRideState & 0x20) {
            if (ksys::phys::InstanceSet* physics = mOwner->getPhysics())
                physics->assignSystemGroupHandler(physics->getSystemGroupHandler(0));
            mRideState &= 0xffcf;
        } else if (mRideState & 0x10) {
            mRideState = (mRideState & 0xffcf) | 0x20;
        }
    }

    calc();
}

void HorseRideInfo::forwardEventJoinRequestToRideActor(void* request) {
    if (ksys::act::Actor* ride_actor =
            sead::DynamicCast<ksys::act::Actor>(mRiddenActorLink.getProc(nullptr, nullptr)))
        ride_actor->forwardEventJoinRequestToConnectedActors(request);
}

}  // namespace uking::act
