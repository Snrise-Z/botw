#include "Game/Actor/actCarriedData.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actCarriedUtils.h"
#include "Game/Actor/actHeldState.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLiftable.h"

namespace uking::act {

namespace {

/// Returns whether any element of @a mtx is NaN.
bool isNan(const sead::Matrix34f& mtx) {
    return sead::Mathf::isNan(mtx.m[0][0]) || sead::Mathf::isNan(mtx.m[0][1]) ||
           sead::Mathf::isNan(mtx.m[0][2]) || sead::Mathf::isNan(mtx.m[0][3]) ||
           sead::Mathf::isNan(mtx.m[1][0]) || sead::Mathf::isNan(mtx.m[1][1]) ||
           sead::Mathf::isNan(mtx.m[1][2]) || sead::Mathf::isNan(mtx.m[1][3]) ||
           sead::Mathf::isNan(mtx.m[2][0]) || sead::Mathf::isNan(mtx.m[2][1]) ||
           sead::Mathf::isNan(mtx.m[2][2]) || sead::Mathf::isNan(mtx.m[2][3]);
}

}  // namespace

CarriedData::CarriedData(ksys::act::Actor* actor) : mActor(actor) {}

void CarriedData::reset() {
    mNoContactFrameCount = 0;
    mRotSpeed = 0.5235988f;
    mMoveSpeed = 10.0f;
    mFlags.makeAllZero();

    if (auto* carrier = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent())) {
        if (ksys::act::isEnemyProfile(carrier))
            mMoveSpeed = 15.0f;
    }

    if (auto* param = mActor->getParam()) {
        if (auto* gparam = param->getRes().mGParamList) {
            if (auto* liftable = gparam->getLiftable()) {
                mFlags.change(Flag::UpdateOffsetEachFrame,
                              liftable->mIsUpdateOffsetEachFrame.ref());
            }
        }
    }
}

// NON_MATCHING: codegen difference only. The carrier matrix is copied to the stack once more and
// the register allocation and instruction scheduling of the two matrix multiplications differ;
// the computed values are identical.
sead::Matrix34f
CarriedData::calcActorMtxInCarrierBoneSpace(const sead::Matrix34f& carrier_mtx) const {
    sead::Matrix34f mtx = mActor->getMtx();
    if (auto* held_state = mActor->getHeldState()) {
        sead::Vector3f shift = sead::Vector3f::zero;
        calcLiftCenterOffsetShift(held_state, &shift, mtx);

        sead::Matrix34f carrier_inv = carrier_mtx;
        if (isNan(carrier_inv))
            return mtx;

        sead::Vector3f delta = mtx.getTranslation() - carrier_mtx.getTranslation();
        carrier_inv.setTranslation(mtx.getTranslation());
        carrier_inv.invert();

        delta = sead::Matrix33f(carrier_inv) * delta;
        mtx.setMul(carrier_inv, mtx);
        mtx.setTranslation(delta);
    }
    return mtx;
}

void CarriedData::setRotSpeedFromLiftRotFrameMaybe(f32 lift_rot_offset, f32 lift_rot_frame) {
    auto* carrier = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent());
    const bool is_player = ksys::act::isPlayerProfile(carrier);
    if (is_player && lift_rot_frame > 0.0f)
        mRotSpeed = sead::Mathf::clampMin(lift_rot_offset / lift_rot_frame, 0.008726646f);
}

void CarriedData::onCarryStart() {
    if (auto* physics = mActor->getPhysics()) {
        physics->restoreRigidBodySetSystemGroupHandlers();
        auto* carrier = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent());
        if (ksys::act::isPlayerProfile(carrier))
            physics->setUseSystemTimeFactor(false);
    }

    if (auto* cc = mActor->getCharacterController()) {
        cc->clearIgnoreImpulses(false);
        mSavedMaxImpulse = cc->getMaxImpulse();
        cc->setMaxImpulse(-1.0f);
        cc->setMotionType(ksys::act::MotionType::Hover);
    } else if (auto* body = mActor->getMainBody()) {
        body->clearIgnoreImpulses(false);
        mSavedMaxImpulse = body->getMaxImpulse();
        body->setMaxImpulse(-1.0f);
        mSavedLinearDamping = body->getLinearDamping();
        mSavedAngularDamping = body->getAngularDamping();

        mFlags.change(Flag::ChangedNoCharStandingOn,
                      !body->hasFlag(ksys::phys::RigidBody::Flag::NoCharStandingOn));
        body->setNoCharStandingOn(true);

        if (mFlags.isOn(Flag::IsDropped))
            body->enableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
    }

    if (auto* chemical = mActor->getChemicalStuff()) {
        mSavedChemicalValue = chemical->mLightningStrikeTimer;
        chemical->mLightningStrikeTimer = 0.0f;
    }

    mFlags.change(Flag::IsCarryBox, mActor->getName() == "CarryBox");
}

void CarriedData::onHeldMaybe() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->clearIgnoreImpulses(true);
        cc->setMaxImpulse(mSavedMaxImpulse);
        cc->setMotionType(ksys::act::MotionType::InAir);
        cc->setVelocity(sead::Vector3f::zero);
        cc->setAngularVelocity(sead::Vector3f::zero);
        return;
    }

    if (auto* body = mActor->getMainBody()) {
        body->clearIgnoreImpulses(true);
        body->setMaxImpulse(mSavedMaxImpulse);
        body->setLinearVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
        body->setAngularVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
        if (mFlags.isOn(Flag::IsDropped))
            body->disableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
    }
}

// NON_MATCHING: codegen difference only. The original inlines the construction of the end
// iterator of the contact point info and only compares the start iterator's index against its
// point count, while our build builds the end iterator with a call. The logic is identical.
void CarriedData::updateNoContactFrameCount() {
    bool has_collision = false;

    if (auto* cc = mActor->getCharacterController()) {
        if (auto* info = cc->getCollisionInfo())
            has_collision = info->getCollidingBodies().size() != 0;

        auto* contact_info = cc->getContactPointInfo();
        if (contact_info && contact_info->getNumContactPoints() != 0 &&
            contact_info->begin() != contact_info->end()) {
            mNoContactFrameCount = 0;
            return;
        }
    } else if (auto* body = mActor->getMainBody()) {
        if (auto* info = body->getCollisionInfo())
            has_collision = info->getCollidingBodies().size() != 0;

        auto* contact_info = body->getContactPointInfo();
        if (contact_info && contact_info->getNumContactPoints() != 0 &&
            contact_info->begin() != contact_info->end()) {
            mNoContactFrameCount = 0;
            return;
        }
    }

    if (has_collision)
        mNoContactFrameCount = 0;
    else if (mNoContactFrameCount <= 9999)
        ++mNoContactFrameCount;
}

void CarriedData::updateLiftOffsetMtxMaybe() {
    auto* held_state = mActor->getHeldState();
    if (!held_state)
        return;

    if (moveCarriedMtxTowardsLiftOffsetMaybe(held_state, mRotSpeed, mMoveSpeed))
        mFlags.set(Flag::AtLiftOffset);
}

}  // namespace uking::act
