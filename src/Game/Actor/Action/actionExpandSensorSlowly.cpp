#include "Game/Actor/Action/actionExpandSensorSlowly.h"

#include <math/seadBoundBox.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Action/actionExpandSensorUtil.h"
#include "Game/RayCastHelper.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"

namespace uking::action {

ExpandSensorSlowly::ExpandSensorSlowly(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ExpandSensorSlowly::~ExpandSensorSlowly() = default;

bool ExpandSensorSlowly::init_(sead::Heap* heap) {
    auto* actor = mActor;
    auto* body = expand_sensor::findAttackBody(actor);
    if (auto* capsule = sead::DynamicCast<ksys::phys::CapsuleRigidBody>(body)) {
        sead::BoundBox3f bounds;
        capsule->getAabbInLocal(&bounds);
        const f32 height = bounds.getHalfSizeY() * 2.0f;
        mLocalHeightOffset.y = height - capsule->getRadius();
        capsule->getVertices(&mVertexA, &mVertexB);
        mPillar.init(sead::Matrix34f::ident, 1.0f, 1.0f, heap, actor);
    }
    return true;
}

// NON_MATCHING: Clang writes the bool argument to the stack before the final -1 argument
// of setAttackParams, rather than after it. The argument values and call order are identical.
void ExpandSensorSlowly::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (auto* body = expand_sensor::findAttackBody(actor)) {
        if (!body->isAddedToWorld())
            body->setTransform(actor->getMtx(), ksys::phys::PropagateToLinkedMotions{true});
        expand_sensor::setAttackParams(actor, *mAtkType_s, *mAtkAttrType_s);
        if (auto* capsule = sead::DynamicCast<ksys::phys::CapsuleRigidBody>(body)) {
            mOriginalHeight = (mVertexB - mVertexA).length();
            sead::Matrix34f mtx;
            actor->getHomeMtx(&mtx);
            mPillar.setMtx(mtx);
            mPillar.setRadius(capsule->getRadius());
            mPillar.setHeight(mOriginalHeight);
        }
        sensorOn();
    }
    mTargetScale = 1.0f;
    mCurrentScale = 1.0f;
    uking::act::setAtIgnoreObstacle(actor, true);
    mFlags.set(Flag::Changeable);
}

void ExpandSensorSlowly::sensorOn() {
    if (mSensorOn)
        return;
    auto* actor = mActor;
    mSensorOn = true;
    mPillar.start(2);
    expand_sensor::ignite(actor);
    if (auto* body = expand_sensor::findAttackBody(actor))
        uking::act::addAttackRigidBodyToWorld(body, nullptr);
}

void ExpandSensorSlowly::sensorOff() {
    auto* actor = mActor;
    if (auto* object = actor->getChemicalObject(0))
        object->resetElementState();
    if (!mSensorOn)
        return;
    mSensorOn = false;
    mPillar.setHeight(0.0f);
    mPillar.stop(false);
    if (auto* body = expand_sensor::findAttackBody(actor))
        uking::act::removeAttackRigidBodyFromWorld(body);
}

void ExpandSensorSlowly::updateSensorScale(ksys::phys::CapsuleRigidBody* capsule) {
    const f32 step = *mAtExpandStep_s;
    // Retraction is immediate; only expansion is limited to one step per frame.
    if (mCurrentScale < mTargetScale) {
        mCurrentScale += step;
        if (mCurrentScale > mTargetScale)
            mCurrentScale = mTargetScale;
    } else {
        mCurrentScale = mTargetScale;
    }

    if (mSensorOn) {
        const auto start = mVertexA;
        capsule->setVertices(start, mVertexB * mCurrentScale);
    }

    if (mShowScale) {
        static constexpr u32 DebugFlags = 0;
        uking::ai::debugPrintMaybe(&DebugFlags, mActor->getMtx().getTranslation(),
                                   sead::Color4f::cGreen, "Scale: %.3f/%.3f /%.3f", mCurrentScale,
                                   mTargetScale, step);
    }
}

void ExpandSensorSlowly::leave_() {
    sensorOff();
}

void ExpandSensorSlowly::loadParams_() {
    getStaticParam(&mAtkAttrType_s, "AtkAttrType");
    getStaticParam(&mAtkType_s, "AtkType");
    getStaticParam(&mOffLength_s, "OffLength");
    getStaticParam(&mOnLength_s, "OnLength");
    getStaticParam(&mAtExpandStep_s, "AtExpandStep");
}

// NON_MATCHING: Register allocation and scheduling differ for the ray origin, the 1.5-radius
// offset (computed after normalizing the axes) and projection of a side hit onto the centre ray.
void ExpandSensorSlowly::calc_() {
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
    bool blocked = false;
    if (StageInfo::getCurrentMapName() == "Dungeon132") {
        // Probe the four sides instead of the centre and project the first hit back onto the axis.
        sead::Vector3f axes[3];
        for (s32 axis = 0; axis < 3; ++axis) {
            axes[axis] = mtx.getBase(axis);
            axes[axis].normalize();
        }
        const auto right = axes[0] * (radius * 1.5f);
        const auto front = axes[2] * (radius * 1.5f);
        for (s32 i = 0; i < 4; ++i) {
            auto side_start = start;
            auto side_end = end;
            switch (i) {
            case 0:
                side_start += right;
                side_end += right;
                break;
            case 1:
                side_start += front;
                side_end += front;
                break;
            case 2:
                side_start -= right;
                side_end -= right;
                break;
            case 3:
                side_start -= front;
                side_end -= front;
                break;
            }
            if (uking::act::raycastEntityGroundAndObjectWithYOffset(side_start, side_end, 0, &hit,
                                                                    nullptr, nullptr, 0.0f)) {
                const f32 fraction = (hit - side_start).length() / (side_end - side_start).length();
                hit = start + (end - start) * fraction;
                blocked = true;
                break;
            }
        }
    } else {
        blocked = uking::act::raycastEntityGroundAndObjectWithYOffset(start, end, 0, &hit, nullptr,
                                                                      nullptr, 0.0f);
    }

    if (blocked) {
        start.rotate(inverse);
        hit.rotate(inverse);
        end.rotate(inverse);
        mTargetScale = (hit.y - start.y) / (end.y - start.y);
        const f32 height = mOriginalHeight * mTargetScale;
        mPillar.setMtx(mtx);
        mPillar.setRadius(radius);
        mPillar.setHeight(height);
        if (height <= *mOffLength_s)
            sensorOff();
        else if (height >= *mOnLength_s)
            sensorOn();
    } else {
        mTargetScale = 1.0f;
        mPillar.setMtx(mtx);
        mPillar.setRadius(radius);
        mPillar.setHeight(mOriginalHeight);
        sensorOn();
    }

    updateSensorScale(capsule);
    if (mSensorOn && mPillar.getRigidBody()) {
        if (auto* pillar = sead::DynamicCast<ksys::phys::CapsuleRigidBody>(mPillar.getRigidBody()))
            pillar->setVertices(sead::Vector3f::zero,
                                sead::Vector3f::ey * (mOriginalHeight * mCurrentScale));
    }
}

}  // namespace uking::action
