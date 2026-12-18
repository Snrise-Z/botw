#include "Game/Actor/AI/aiMagneSliderBlockRootThunder.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/Constraint/physFixedCs.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

MagneSliderBlockRootThunder::MagneSliderBlockRootThunder(const InitArg& arg)
    : MagneShaftRootBase(arg) {}

MagneSliderBlockRootThunder::~MagneSliderBlockRootThunder() {
    if (mConstraint) {
        ksys::phys::Constraint::destroy(mConstraint);
        mConstraint = nullptr;
    }
}

bool MagneSliderBlockRootThunder::init_(sead::Heap* heap) {
    if (!MagneShaftRootBase::init_(heap))
        return false;

    auto* actor = mActor;
    if (!actor)
        return true;

    auto* body = actor->findPhysicsBodyByName("BodyParts_00", "Body");
    if (!body)
        return true;

    if (auto* info = body->getContactPointInfo())
        info->setContactCallback(&mContactCallback);

    auto* main_body = actor->getMainBody();
    if (!main_body)
        return true;

    ksys::phys::FixedCs::Param param;
    param.mBodyA = main_body;
    param.mBodyB = body;
    mConstraint = ksys::phys::FixedCs::make(param, heap);
    return true;
}

void MagneSliderBlockRootThunder::enter_(ksys::act::ai::InlineParamPack* params) {
    MagneShaftRootBase::enter_(params);

    if (auto* actor = mActor) {
        if (auto* body = actor->findPhysicsBodyByName("BodyParts_00", "Body")) {
            body->addToWorld();
            // The callback compares ground contact normals with the first base vector of the
            // block's transform.
            mContactCallback.mAxis = body->getTransform().getBase(0);
        }
    }

    if (auto* constraint = sead::DynamicCast<ksys::phys::FixedCs>(mConstraint)) {
        // Attach both bodies with the same (identity) transform.
        sead::Matrix34f mtx;
        mtx.makeIdentity();
        constraint->setInBodySpace(mtx, mtx);
        constraint->enable();
    }
}

void MagneSliderBlockRootThunder::calc_() {
    MagneShaftRootBase::calc_();
}

void MagneSliderBlockRootThunder::leave_() {
    MagneShaftRootBase::leave_();

    if (mConstraint && mConstraint->isEnabled())
        mConstraint->disable();

    if (auto* actor = mActor) {
        if (auto* body = actor->findPhysicsBodyByName("BodyParts_00", "Body"))
            body->removeFromWorld();
    }
}

void MagneSliderBlockRootThunder::loadParams_() {
    MagneShaftRootBase::loadParams_();
}

ksys::phys::RigidBody* MagneSliderBlockRootThunder::getMainRigidBody() {
    auto* actor = mActor;
    if (!actor)
        return nullptr;
    return actor->findPhysicsBodyByName("BodyParts_00", "Body");
}

bool MagneSliderBlockRootThunder::ContactCallback::invoke(
    ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
    const ksys::phys::ContactPointInfo::Event& event) {
    if (event.body->getContactLayer() != ksys::phys::ContactLayer::EntityGround)
        return true;

    if (sead::Mathf::abs(event.separating_normal->dot(mAxis)) < 0.9f) {
        *should_disable = ksys::phys::ContactPointInfo::ShouldDisableContact::Yes;
        return false;
    }
    return true;
}

}  // namespace uking::ai
