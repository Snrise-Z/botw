#include "Game/Actor/Area/actAreaActor.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCylinder.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyPolytope.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/HeapUtil.h"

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
        ksys::phys::ContactPointInfo::make(heap, 128, sead::SafeString::cEmptyString, 0, 0, 0);
    mContactPointInfo->setOnlyPenetratingContacts(1);

    setUpContactLayers();
    initPhysics(heap);
    return true;
}

void AreaActor::onEnterCalcInit() {
    mHasContact = checkLinkBasicSig();
    initColTransform();
    getMapObject()->stubbed(false);
}

// NON_MATCHING: the transform source selection is compiled as separate conditional stores
// instead of a single conditional select, and the accessor destructor is scheduled differently.
void AreaActor::initColTransform() {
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
        refreshState();
    }

    if (!mSpecialJobTypesMaskOverride.isOnBit(0)) {
        refreshState();
    } else {
        bool has_contact = false;

        if (mCollisionInfo && !mCollisionInfo->getCollidingBodies().isEmpty())
            has_contact = true;
        else if (mContactPointInfo && mContactPointInfo->getNumContactPoints() != 0 &&
                 mContactPointInfo->begin() != mContactPointInfo->end())
            has_contact = true;

        if (has_contact) {
            const bool had_contact = mHasContact;
            refreshState();
            if (!had_contact)
                mHasContact = true;
        } else if (mHasContact) {
            mHasContact = false;
            refreshState();
        }
    }

    decrementSkipJobPushTimer();

    if (!shouldSkipJobPush(ksys::act::JobType::PreCalc))
        return;

    setVelocityControlEnabled(true);
    handleFadeAndDeleteDistance();

    auto* body = getColBody();
    if (body && mDebugDrawColBody) {
        sead::Color4f color(0, 0, 0, 0.1f);
        body->setColor(sead::Color4f::cRed, &color, true);
    }
}

// NON_MATCHING: the debug colour temporaries are materialised in different stack slots, so the
// frame layout differs.
void AreaActor::preCalc() {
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

void AreaActor::postCalc() {
    sead::Matrix34f mtx;
    getFollowedTransform(&mtx);
    mMtx = mtx;
    nullsub_4648();

    if (mRigidBody && mRigidBody->isSensor())
        mRigidBody->changePositionAndRotation(mMtx);
}

void AreaActor::applyMaterialMask(ksys::phys::MaterialMask& mask) {
    if (mMaterialMaskSetter == nullptr)
        return;

    (this->*mMaterialMaskSetter)(mask);
}

void AreaActor::setUpMaterialMask() {
    ksys::phys::MaterialMask mask(0u);
    applyMaterialMask(mask);
}

void AreaActor::setUpColBody(ksys::phys::RigidBody* body) {
    body->setCollisionInfo(mCollisionInfo);
    body->setContactPointInfo(mContactPointInfo);
    body->updateCollidableQualityType(true);
}

void AreaActor::setAreaSphereBodyMaterialMask(ksys::phys::MaterialMask& mask) {
    if (auto* body = sead::DynamicCast<ksys::phys::SphereRigidBody>(mRigidBody))
        body->setMaterialMask(mask);
}

void AreaActor::setAreaCapsuleBodyMaterialMask(ksys::phys::MaterialMask& mask) {
    if (auto* body = sead::DynamicCast<ksys::phys::CapsuleRigidBody>(mRigidBody))
        body->setMaterialMask(mask);
}

void AreaActor::setAreaCylinderBodyMaterialMask(ksys::phys::MaterialMask& mask) {
    if (auto* body = sead::DynamicCast<ksys::phys::CylinderRigidBody>(mRigidBody))
        body->setMaterialMask(mask);
}

void AreaActor::setAreaPolytopeBodyMaterialMask(ksys::phys::MaterialMask& mask) {
    if (auto* body = sead::DynamicCast<ksys::phys::PolytopeRigidBody>(mRigidBody))
        body->setMaterialMask(mask);
}

void AreaActor::getFollowedTransform(sead::Matrix34f* mtx) {
    if (!mtx)
        return;

    if (mShape == Shape::Hull) {
        if (auto* body = getColBody())
            *mtx = body->getTransform();
        return;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireSensorBindActor(&accessor, this);
    if (!accessor.hasProc()) {
        getHomeMtx(mtx);
        return;
    }

    sead::Matrix34f inv;
    sead::Matrix34f self_mtx;
    sead::Matrix34f linked_mtx;
    {
        ksys::act::ActorLinkConstDataAccess self_accessor(this);
        if (self_accessor.hasProc()) {
            if (auto* object = self_accessor.getMapObject()) {
                const sead::Vector3f rotate = object->getRotate();
                const sead::Vector3f translate = object->getTranslate();
                self_mtx.makeRT(rotate, translate);
            } else {
                ksys::act::acc::getHomeMtx(self_accessor, &self_mtx);
            }
        }
    }

    if (accessor.hasProc()) {
        if (auto* object = accessor.getMapObject()) {
            const sead::Vector3f rotate = object->getRotate();
            const sead::Vector3f translate = object->getTranslate();
            linked_mtx.makeRT(rotate, translate);
        } else {
            ksys::act::acc::getHomeMtx(accessor, &linked_mtx);
        }
    }

    inv.setInverse(linked_mtx);
    inv.setMul(inv, self_mtx);
    mtx->setMul(accessor.getActorMtx(), inv);
}

void AreaActor::setCharacterStandingOnEnabled(bool enabled) {
    if (auto* body = getColBody())
        body->setNoCharStandingOn(!enabled);
}

bool AreaActor::isCharacterStandingOnEnabled() const {
    auto* body = getColBody();
    return body && !body->hasFlag(ksys::phys::RigidBody::Flag::NoCharStandingOn);
}

// NON_MATCHING: the placement link loop is materialised as an index-based iterator with a
// bounds-adjusted pointer instead of a plain pointer walk, and the temporary strings are laid out
// differently; the logic is identical.
ksys::phys::RigidBody* AreaActor::getColBody() const {
    if (mShape != Shape::Hull)
        return mRigidBody;

    auto* object = getMapObject();
    if (!object)
        return nullptr;

    auto* link_data = object->getLinkData();
    if (!link_data)
        return nullptr;

    ksys::act::Actor* actor = nullptr;
    for (const auto& link : link_data->mLinksOther.links) {
        if (link.type != ksys::map::MapLinkDefType::AreaCol)
            continue;

        auto* other_obj = link.other_obj;
        if (!other_obj)
            continue;

        actor = other_obj->tryGetActor(false);
        if (actor)
            break;
    }

    if (!actor)
        return nullptr;

    auto* body = actor->findPhysicsBodyByName("GeneralSensor", "Area_Col");
    if (!body)
        return nullptr;

    if (actor->hasPhysicsBody(body)) {
        sead::FixedSafeString<128> placement_name;
        sead::FixedSafeString<128> unique_name;
        getPlacementNameAndUniqueName(&placement_name, &unique_name);
    }

    return body;
}

ksys::phys::ContactLayer AreaActor::getContactLayer() const {
    return ksys::phys::ContactLayer::size();
}

ksys::phys::RigidBody* AreaActor::getRigidBody() {
    return nullptr;
}

void AreaActor::setUpContactLayers() {}

ksys::phys::CollisionInfo*
AreaActor::getCollisionInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* area = sead::DynamicCast<AreaActor>(accessor.getActor());
    return area ? area->mCollisionInfo : nullptr;
}

ksys::phys::ContactPointInfo*
AreaActor::getContactPointInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* area = sead::DynamicCast<AreaActor>(accessor.getActor());
    return area ? area->mContactPointInfo : nullptr;
}

bool AreaActor::isContactLayersEnabled(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* mgr = ksys::act::BaseProcMgr::instance();
    if (!mgr || mgr->getStatus() != ksys::act::BaseProcMgr::Status::ProcessingActorJobs)
        return false;

    auto* area = sead::DynamicCast<AreaActor>(accessor.getActor());
    return area && area->mContactLayersEnabled;
}

// NON_MATCHING: this compiler hoists the member and scale loads above the getShape() call and
// schedules the tail call differently; the logic is identical (the function is the same size).
void AreaActor::reloadPlacementParamsForDebug() {
    if (mShape != getShape() || mShapeScale != mScale) {
        if (sead::Heap* heap = ksys::util::getDebugHeap()) {
            mShape = getShape();
            mShapeScale = mScale;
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

            mCollisionInfo = ksys::phys::CollisionInfo::make(heap, sead::SafeString::cEmptyString);
            mContactPointInfo = ksys::phys::ContactPointInfo::make(
                heap, 128, sead::SafeString::cEmptyString, 0, 0, 0);
            mContactPointInfo->setOnlyPenetratingContacts(1);

            setUpContactLayers();
            initPhysics(heap);
            initColTransform();
        }
    }

    refreshState();
}

AreaActor::Shape AreaActor::getShape() const {
    sead::SafeString shape;
    if (!getRootAi() || !getRootAi()->getMapUnitParam(&shape, "Shape"))
        shape = "Sphere";

    static const char* const sShapeNames[] = {"Sphere", "Box", "Capsule", "Cylinder", "Hull"};
    for (s32 i = 0; i < 5; ++i) {
        if (shape == sShapeNames[i])
            return static_cast<Shape>(i);
    }

    return Shape::Sphere;
}

}  // namespace uking::act
