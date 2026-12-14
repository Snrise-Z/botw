#include "Game/Actor/Area/actAreaActor.h"

#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcAccessor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/SafeDelete.h"

namespace uking::act {

AreaActor::AreaActor(const CreateArg& arg) : Actor(arg) {}

void AreaActor::resetCollisionSetUp() {
    mCollisionSetUp = 0;
}

int AreaActor::getCalcTiming() {
    return 0;
}

void AreaActor::notifyAreaColLinkedActors() {}

ksys::phys::RigidBody* AreaActor::getColBody() {
    return static_cast<const AreaActor*>(this)->getColBody();
}

bool AreaActor::shouldInit_() {
    BaseProc::shouldInit_();
    mJobHandlers[int(ksys::act::JobType::Calc2)] = nullptr;
    mShape = getShape();
    mShapeScale = mScale;
    return true;
}

ksys::act::BaseProc::PreDeletePrepareResult AreaActor::prepareForPreDelete_() {
    if (mRigidBody) {
        mRigidBody->removeFromWorldAndResetLinks();
        if (mRigidBody->isAddedToWorld())
            return ksys::act::BaseProc::PreDeletePrepareResult::NotDone;
    }

    if (auto* body = getColBody()) {
        body->setCollisionInfo(nullptr);
        body->setContactPointInfo(nullptr);
    }

    return isDonePreparingForPreDelete();
}

void AreaActor::preDelete2_(const PreDeleteArg& arg) {
    mMaterialMaskSetter = nullptr;

    if (mRigidBody) {
        if (mRigidBody->isAddedToWorld())
            mRigidBody->removeFromWorldImmediatelyAndResetLinks();
        if (mRigidBody) {
            delete mRigidBody;
            mRigidBody = nullptr;
        }
    }

    if (mCollisionInfo) {
        ksys::phys::CollisionInfo::free(mCollisionInfo);
        mCollisionInfo = nullptr;
    }

    if (mContactPointInfo) {
        ksys::phys::ContactPointInfo::free(mContactPointInfo);
        mContactPointInfo = nullptr;
    }
}

bool AreaActor::prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) {
    mCollisionInfo = ksys::phys::CollisionInfo::make(heap, sead::SafeString::cEmptyString);
    mContactPointInfo =
        ksys::phys::ContactPointInfo::make(heap, 0x80, sead::SafeString::cEmptyString, 0, 0, 0);
    mContactPointInfo->set30(1);

    setUpContactLayers();
    initPhysics(heap);
    return true;
}

void AreaActor::initMaybe() {
    mHasContact = checkLinkBasicSig();
    init_m64();
    getMapObject()->stubbed(false);
}

// NON_MATCHING: the transform source selection is compiled as separate conditional stores
// instead of a single conditional select, and the accessor destructor is scheduled differently.
void AreaActor::init_m64() {
    if (mShape == Shape::Hull) {
        mTransformSource = TransformSource::Hull;
    } else {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireSensorBindActor(&accessor, this);
        if (accessor.hasProc())
            mTransformSource = TransformSource::LinkedActor;
        else
            mTransformSource = getFieldBodyGroupId() == -1 ? TransformSource::OwnTransform :
                                                             TransformSource::FieldBodyGroup;

        if (mTransformSource == TransformSource::OwnTransform)
            mJob1.bind(this, &AreaActor::job1_2);
    }

    if (mShape == Shape::Hull) {
        auto* body = getColBody();
        if (body) {
            mMtx = body->getTransform();
            nullsub_4648();
        }
    } else {
        sead::Matrix34f mtx;
        getHomeMtx(&mtx);
        mMtx = mtx;
        nullsub_4648();

        if (mRigidBody && !mRigidBody->isAddedToWorld())
            mRigidBody->setTransform(mMtx, ksys::phys::PropagateToLinkedMotions(true));
    }
}

// NON_MATCHING: the contact point iterator temporary and the debug colour arguments are
// materialised in different stack slots, so the frame layout differs.
void AreaActor::onJobPush2_(ksys::act::JobType type) {
    if (type != ksys::act::JobType::PreCalc)
        return;

    deleteIfPlacementStuff();

    if (mRigidBody) {
        mRigidBody->setLinearVelocity(sead::Vector3f::zero);
        mRigidBody->setAngularVelocity(sead::Vector3f::zero);
    }

    if (mTransformSource == TransformSource::LinkedActor ||
        mTransformSource == TransformSource::FieldBodyGroup) {
        m107();
    }

    if (!mSpecialJobTypesMaskOverride.isOnBit(0)) {
        m107();
    } else {
        bool has_contact = false;

        if (mCollisionInfo && !mCollisionInfo->getCollidingBodies().isEmpty())
            has_contact = true;
        else if (mContactPointInfo && mContactPointInfo->getNumContactPoints() != 0 &&
                 mContactPointInfo->begin() != mContactPointInfo->end())
            has_contact = true;

        if (has_contact) {
            const bool had_contact = mHasContact;
            m107();
            if (!had_contact)
                mHasContact = true;
        } else if (mHasContact) {
            mHasContact = false;
            m107();
        }
    }

    decrementSkipJobPushTimer();

    if (!shouldSkipJobPush(ksys::act::JobType::PreCalc))
        return;

    x_14(true);
    x_16();

    auto* body = getColBody();
    if (body && mDebugDrawColBody) {
        sead::Color4f color(0, 0, 0, 0.1f);
        body->setColor(sead::Color4f::cRed, &color, true);
    }
}

// NON_MATCHING: the debug colour temporaries are materialised in different stack slots, so the
// frame layout differs.
void AreaActor::calcMaybe() {
    if (!mSpecialJobTypesMaskOverride.isOnBit(0))
        notifyAreaColLinkedActors();

    if (auto* body = getColBody()) {
        if (mCollisionSetUp != 1) {
            setUpColBody(body);
            setUpMaterialMask();
            mCollisionSetUp = 1;
        }

        if (!body->isAddedToWorld())
            body->addToWorld();
    }

    if (mRigidBody) {
        if (!mRigidBody->isSensor()) {
            sead::Matrix34f mtx;
            getFollowedTransform(&mtx);
            mRigidBody->changePositionAndRotation(mtx);
        }

        if (mRigidBody && mRigidBody->isSensor() &&
            mTransformSource == TransformSource::OwnTransform)
            mRigidBody->changePositionAndRotation(mMtx);
    }

    if (auto* body = getColBody()) {
        if (mDebugDrawColBody) {
            sead::Color4f color(0, 0, 0, 0.1f);
            body->setColor(sead::Color4f::cRed, &color, true);
        }
    }
}

void AreaActor::updatePositionMaybe() {
    sead::Matrix34f mtx;
    getFollowedTransform(&mtx);
    mMtx = mtx;
    nullsub_4648();

    if (mRigidBody && mRigidBody->isSensor())
        mRigidBody->changePositionAndRotation(mMtx);
}

}  // namespace uking::act
