#include "Game/Actor/Player/actWakeBoardPhysics.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Profiles/actRopeBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

WakeBoardPhysics::~WakeBoardPhysics() = default;

// NON_MATCHING: the inlined default constructor's member stores are scheduled before the rigid
// body name lookups instead of being interleaved with them, and register allocation differs. The
// lookups, allocations and assignments are otherwise identical.
WakeBoardPhysics* WakeBoardPhysics::make(ksys::phys::InstanceSet* instance, sead::Heap* heap) {
    auto* rigid_body_set = instance->findBodyGroupByName("Player");
    if (!rigid_body_set)
        return nullptr;

    auto* physics = new (heap, 8) WakeBoardPhysics;

    physics->mBody = rigid_body_set->findBodyByHavokName("SurfingBody");
    physics->mCharacterController = instance->getCharacterController();
    physics->mContactPointInfo =
        instance->getContactPointInfo(instance->findContactPointInfo("Surfing"));
    physics->mCollisionInfo =
        instance->getCollisionInfo(instance->findCollisionInfo("SurfingBody"));

    physics->mBody->getInertiaLocal(&physics->mInertiaLocal);
    physics->mLinearDamping = physics->mBody->getLinearDamping();
    physics->mAngularDamping = physics->mBody->getAngularDamping();
    physics->mMaxAngularVelocity = physics->mBody->getMaxAngularVelocity();

    return physics;
}

void WakeBoardPhysics::free(WakeBoardPhysics* physics) {
    delete physics;
}

// NON_MATCHING: only the order in which the three velocity components are stored and the
// epsilon load are scheduled differs. The values and the calls are identical.
void WakeBoardPhysics::clearHorizontalVelocity() {
    const sead::Vector3f velocity = mBody->getLinearVelocity();
    mBody->setLinearVelocity(sead::Vector3f(0.0f, velocity.y, 0.0f));
}

void WakeBoardPhysics::stop() {
    mFlags &= ~1;

    if (mRider) {
        auto* child = mRider->getConnectedCalcChild();
        if (sead::IsDerivedFrom<ksys::act::RopeBase>(child)) {
            static_cast<ksys::act::RopeBase*>(child)->removeRigidBodiesFromWorld();
            child->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
    }

    mFlags &= ~0x10;
    mBody->triggerScheduledMotionTypeChange();
    mBody->setInertiaLocal(mInertiaLocal);
    mBody->setLinearDamping(mLinearDamping);
    mBody->removeFromWorld();
    mConnectRopeBody = nullptr;
    mCharacterController->setMotionType(ksys::act::MotionType::Normal);
}

// NON_MATCHING: the two comparisons used to select the animation name are emitted in the
// opposite order. The state computation and calls are identical.
void WakeBoardPhysics::updateBoardingAS(ksys::as::ASList* as_list, bool* grounded) {
    if (as_list->invokeSequenceCallback(0x16, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0,
                                        true))
        return;

    s32 state;
    if (*grounded && !(mFlags & 2)) {
        state = 1;
    } else if (!(mFlags & 2)) {
        state = -1;
    } else {
        state = mBoardingASState == 0 ? -1 : 0;
    }

    const char* name = nullptr;
    if (state == 1)
        name = "WakeBoardAir";
    else if (state == 0)
        name = "WakeBoarding";

    if (!name)
        return;

    as_list->startAnimationMaybe(-1.0f, -1.0f, name, 0, 0, true);
    as_list->startAnimationMaybe(-1.0f, -1.0f, name, 1, 0, true);
    mBoardingASState = state;
}

// NON_MATCHING: the contact point iterator is materialised once instead of twice and register
// allocation differs, which makes this build smaller. The contact checks and the normal sum are
// identical.
void WakeBoardPhysics::updateGroundContact(bool* grounded) {
    *grounded = (mFlags >> 1) & 1;

    sead::Vector3f com;
    mBody->getCenterOfMassInWorld(&com);

    sead::Vector3f contact_sum = sead::Vector3f::zero;

    mCollisionInfo->lock();
    for (auto* colliding = mCollisionInfo->getCollidingBodies().front(); colliding;
         colliding = mCollisionInfo->getCollidingBodies().next(colliding)) {
        ksys::phys::RigidBody* other = colliding->bodies[0];
        if (!other)
            continue;

        ksys::phys::ContactPointInfo* contact_info = other->getContactPointInfo();
        if (!contact_info || contact_info->getNumContactPoints() == 0)
            continue;

        const auto end = contact_info->end();
        for (auto it = contact_info->begin(); it != end; ++it) {
            sead::Vector3f point;
            it.getPointPosition(&point, ksys::phys::ContactPointInfo::Iterator::Point::BodyA);

            if (point.y - com.y <= 0.5f)
                contact_sum -= it.getPoint()->separating_normal;
        }
    }
    mCollisionInfo->unlock();

    bool new_grounded = false;
    if (contact_sum != sead::Vector3f::zero) {
        const f32 length = contact_sum.normalize();
        if (length > sead::Mathf::epsilon()) {
            const sead::Vector3f up_cross = contact_sum.cross(sead::Vector3f::ey);
            const f32 angle =
                sead::Mathf::atan2(up_cross.length(), contact_sum.dot(sead::Vector3f::ey));
            new_grounded = sead::Mathf::rad2deg(angle) <= 75.0f;
        }
    }

    mFlags = new_grounded ? (mFlags | 2) : (mFlags & ~2);

    if ((mFlags & 0x12) == 0x12) {
        mFlags &= ~0x10;
        if (mBody->getMotionType() != ksys::phys::MotionType::Fixed) {
            mBody->updateMotionTypeRelatedFlags();
            mBody->changeMotionType(ksys::phys::MotionType::Fixed);
        }
    }
}

}  // namespace uking::act
