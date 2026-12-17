#include "Game/Actor/MagneComponent.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"

namespace uking {

MagneComponent::MagneComponent() {
    mFlags.setBitOn(0);
}

MagneComponent::~MagneComponent() {
    cancelMagneGrabIfTarget();
}

void MagneComponent::cancelMagneGrabIfTarget() {
    auto* mgr = MagneMgr::instance();
    if (!mgr)
        return;

    if (mgr->mGrabbedComponent.load() == this) {
        endMagneGrab(&mgr->mGrabState, 0);
    } else if (mgr->mMagneTargetActorLink.hasProcById(mActor)) {
        mgr->requestCancelMagneGrab();
    }
}

bool MagneComponent::isMagneGrabbed() const {
    if (!mFlags.isBitOn(2))
        return false;
    auto* mgr = MagneMgr::instance();
    return mgr && mgr->isMagneGrabbing();
}

// NON_MATCHING: the compiler keeps `this` in a callee-saved register next to the flag
// address and places one flag reload and the skip branch slightly differently.
void MagneComponent::setMagneEnabled(bool enabled) {
    if (mFlags.isBitOn(0)) {
        if (!enabled && mFlags.isBitOn(1)) {
            mActor->resetStasisFlags(3);
            mFlags.setBitOff(7);
        }
    }

    if (!mFlags.isBitOn(0) && enabled && mFlags.isBitOn(1))
        mActor->setStasisFlags(1);

    if (enabled)
        mFlags.setBitOn(0);
    else
        mFlags.setBitOff(0);
}

bool MagneComponent::isMagneEnabled() const {
    return mFlags.isBitOn(0);
}

bool MagneComponent::isMagneGrabBlockedByContact() const {
    if (mFlags.isBitOn(8))
        return true;
    return mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsGearMgrTarget);
}

// NON_MATCHING: the flag bit is cleared before the rigid body loop instead of on the
// "no metal body" exit paths, so the atomic flag update sits in a slightly different place.
void MagneComponent::init(ksys::act::Actor* actor) {
    mActor = actor;
    mFlags.setBitOff(1);

    if (actor) {
        if (auto* bodies = actor->getRigidBodyByName(uking::act::getStr_Tgt().cstr())) {
            const auto& rigid_bodies = bodies->getRigidBodies();
            const s32 num_bodies = rigid_bodies.size();
            for (s32 i = 0; i < num_bodies; ++i) {
                if (isMetalRigidBody(rigid_bodies[i])) {
                    mFlags.setBitOn(1);
                    break;
                }
            }
        }
    }

    if (mFlags.isBitOn(1)) {
        mActor->setStasisFlags(1);
        updateTerrorRadiusFromActorBoundsMaybe();
    }

    mFlags.setBitOff(3);
}

}  // namespace uking
