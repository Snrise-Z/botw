#include "Game/Actor/Action/actionExpandSensor.h"

#include <math/seadBoundBox.h>
#include "Game/Actor/Action/actionExpandSensorUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"

namespace uking::action {

ExpandSensor::ExpandSensor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ExpandSensor::~ExpandSensor() = default;

bool ExpandSensor::init_(sead::Heap* heap) {
    auto* actor = mActor;
    auto* body = expand_sensor::findAttackBody(actor);
    if (auto* capsule = sead::DynamicCast<ksys::phys::CapsuleRigidBody>(body)) {
        const f32 radius = capsule->getRadius();
        sead::BoundBox3f bounds;
        capsule->getAabbInLocal(&bounds);
        mLocalHeightOffset.y = bounds.getHalfSizeY() * 2.0f - radius;
        capsule->getVertices(&mVertexA, &mVertexB);
        mPillar.init(sead::Matrix34f::ident, 1.0f, 1.0f, heap, actor);
    }
    return true;
}

// NON_MATCHING: Clang writes the bool argument to the stack before the final -1 argument
// of setAttackParams, rather than after it. The argument values and call order are identical.
void ExpandSensor::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (auto* body = expand_sensor::findAttackBody(actor)) {
        if (!body->isAddedToWorld())
            body->setTransform(actor->getMtx(), ksys::phys::PropagateToLinkedMotions{true});
        expand_sensor::setAttackParams(actor, *mAtkType_s, *mAtkAttrType_s);
        if (auto* capsule = sead::DynamicCast<ksys::phys::CapsuleRigidBody>(body)) {
            sead::Matrix34f mtx;
            actor->getHomeMtx(&mtx);
            mOriginalHeight = (mVertexB - mVertexA).length();
            mPillar.setMtx(mtx);
            mPillar.setRadius(capsule->getRadius());
            mPillar.setHeight(mOriginalHeight);
        }
        sensorOn();
    }
    uking::act::setAtIgnoreObstacle(actor, true);
    mFlags.set(Flag::Changeable);
}

void ExpandSensor::sensorOn() {
    auto* actor = mActor;
    if (auto* body = expand_sensor::findAttackBody(actor))
        uking::act::addAttackRigidBodyToWorld(body, nullptr);
    if (!mSensorOn) {
        mPillar.start(2);
        mSensorOn = true;
    }
    expand_sensor::ignite(actor);
}

void ExpandSensor::sensorOff() {
    auto* actor = mActor;
    if (auto* body = expand_sensor::findAttackBody(actor))
        uking::act::removeAttackRigidBodyFromWorld(body);
    mPillar.setHeight(0.0f);
    mPillar.stop(false);
    mSensorOn = false;
    if (auto* object = actor->getChemicalObject(0))
        object->resetElementState();
}

void ExpandSensor::leave_() {
    sensorOff();
}

void ExpandSensor::loadParams_() {
    getStaticParam(&mAtkAttrType_s, "AtkAttrType");
    getStaticParam(&mAtkType_s, "AtkType");
    getStaticParam(&mOffLength_s, "OffLength");
    getStaticParam(&mOnLength_s, "OnLength");
}

// NON_MATCHING: Clang reorders the independent ray-origin components and recomputes the two
// vertex addresses on a miss instead of keeping them live across the ray cast.
void ExpandSensor::calc_() {
    auto* actor = mActor;
    sead::Matrix34f mtx, inverse;
    expand_sensor::getPillarTransform(&mtx, actor);
    inverse.setInverse(mtx);
    auto start = expand_sensor::getRayOrigin(mtx);
    auto* capsule =
        sead::DynamicCast<ksys::phys::CapsuleRigidBody>(expand_sensor::findAttackBody(actor));
    if (!capsule)
        return;

    const f32 radius = capsule->getRadius();
    sead::Vector3f end, hit;
    expand_sensor::offsetRayEndpoints(&start, &end, mtx, mVertexA, mVertexB, radius);
    if (!uking::act::raycastEntityGroundAndObjectWithYOffset(start, end, 0, &hit, nullptr, nullptr,
                                                             0.0f)) {
        capsule->setVertices(mVertexA, mVertexB);
        mPillar.setMtx(mtx);
        mPillar.setRadius(radius);
        mPillar.setHeight(mOriginalHeight);
        sensorOn();
        return;
    }

    // Only the differences along the pillar's local Y axis matter here.
    start.rotate(inverse);
    hit.rotate(inverse);
    end.rotate(inverse);
    const f32 scale = (hit.y - start.y) / (end.y - start.y);
    const auto vertex_a = mVertexA;
    capsule->setVertices(vertex_a, mVertexB * scale);
    const f32 height = scale * mOriginalHeight;
    mPillar.setMtx(mtx);
    mPillar.setRadius(radius);
    mPillar.setHeight(height);
    if (height <= *mOffLength_s)
        sensorOff();
    else if (height >= *mOnLength_s)
        sensorOn();
}

}  // namespace uking::action
