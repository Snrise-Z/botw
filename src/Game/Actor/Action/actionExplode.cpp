#include "Game/Actor/Action/actionExplode.h"

#include <gsys/gsysModel.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceActorLink.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

Explode::Explode(const InitArg& arg) : ksys::act::ai::Action(arg) {}

Explode::~Explode() {
    if (mAtkSensor) {
        delete mAtkSensor;
        mAtkSensor = nullptr;
    }
}

bool Explode::init_(sead::Heap* heap) {
    mAtkSensor = new (heap) uking::act::AtkSensor(mActor);
    return mAtkSensor != nullptr;
}

void Explode::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    setupExplodeBody();

    if (auto* body = mActor->getMainBody()) {
        body->setContactLayerAndGroundHit(ksys::phys::ContactLayer::EntityNoHit,
                                          ksys::phys::GroundHit::HitAll);
        body->changeMotionType(ksys::phys::MotionType::Keyframed);
        body->setLinearVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
        body->setAngularVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
    }

    uking::act::disableAttClientsAndTgtBodyContact(mActor);

    if (*mIsVanish_s) {
        // Hide the unit while the explosion effect plays.
        if (auto* model = actor->getModel())
            model->getUnits()[0]->mFlags &= ~gsys::ModelInfo::Visible;
    }

    ksys::act::disableAllAttClients(actor);
    mTimer.reset(*mExplodeTime_s);

    if (auto* chemical = actor->getChemicalStuff()) {
        // The element is already ignited when it is in the Ignited state.
        if (chemical->mElementState != ksys::act::ElementState::Ignited)
            chemical->ignite();
    }
}

void Explode::leave_() {
    if (mAtkBody)
        uking::act::removeAttackRigidBodyFromWorld(mAtkBody);

    if (!*mIsDelete_s) {
        if (auto* physics = mActor->getPhysics()) {
            physics->resetRigidBodyMotion();
            physics->applyRigidBodyParams();
        }
    }
}

void Explode::loadParams_() {
    getStaticParam(&mSizeUpTime_s, "SizeUpTime");
    getStaticParam(&mExplodeTime_s, "ExplodeTime");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mUseDefaultEffect_s, "UseDefaultEffect");
    getStaticParam(&mIsDelete_s, "IsDelete");
    getStaticParam(&mIsDamageGuarantee_s, "IsDamageGuarantee");
    getStaticParam(&mIsVanish_s, "IsVanish");
}

// NON_MATCHING: the compiler addresses the actor pointer load relative to the timer address it
// had already computed instead of the object base; all calls, conditions and values are identical.
void Explode::calc_() {
    if (!mAtkBody) {
        setFailed();
        return;
    }

    if (mTimer.value <= sead::Mathf::epsilon()) {
        auto* actor = mActor;
        uking::act::removeAttackRigidBodyFromWorld(mAtkBody);

        if (actor->getConnectedCalcParent())
            actor->resetConnectedCalcParent(false);

        if (*mIsDelete_s)
            uking::ai::callDeleteAndCreateDropAndEmit(actor, 0);

        setFinished();
        return;
    }

    mTimer.update();

    const f32 radius_step = mRadiusRate * ksys::VFR::instance()->getDeltaFrame();
    sead::Mathf::chase(&mCurrentRadius, mTargetRadius, radius_step);
    mAtkBody->setRadius(mCurrentRadius);
}

ksys::phys::SphereRigidBody* Explode::findExplodeBody() {
    auto* body_group = mActor->getPhysics()->findBodyGroupByName(uking::act::getStr_Atk());
    if (!body_group)
        return nullptr;

    return sead::DynamicCast<ksys::phys::SphereRigidBody>(
        body_group->findBodyByHavokName("AtkExplode"));
}

void Explode::setupExplodeBody() {
    mAtkBody = findExplodeBody();
    if (!mAtkBody)
        return;

    setExplodeAttackParams(mAtkSensor);
    mAtkBody->setUserTag(mAtkSensor);

    const f32 radius = mAtkBody->getRadius();
    mTargetRadius = radius;

    f32 radius_rate = radius;
    if (*mSizeUpTime_s != 0)
        radius_rate = radius / static_cast<f32>(*mSizeUpTime_s);
    mRadiusRate = radius_rate;

    mAtkBody->setTransform(mActor->getMtx(), ksys::phys::PropagateToLinkedMotions{true});
    mCurrentRadius = 0.001f;
    mAtkBody->setRadius(0.001f);
    uking::act::addAttackRigidBodyToWorld(mAtkBody, nullptr);
}

void Explode::setExplodeAttackParams(uking::act::AtkSensor* sensor) {
    const s32 attack_attr = getAttackAttr();
    f32 power =
        static_cast<f32>(mActor->getParam()->getRes().mGParamList->getAttack()->mPower.ref());

    if (const auto* actor_link = mActor->getParam()->getRes().mActorLink) {
        if (actor_link->hasTag(ksys::act::tags::Arrow)) {
            if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(mActor))
                power *= bullet->mBowBaseAttackPowerRatio;
        }
    }

    sensor->setAttackParams(
        0.0f, 0x10, attack_attr, static_cast<s32>(power),
        mActor->getParam()->getRes().mGParamList->getAttack()->mImpulse.ref(),
        mActor->getParam()->getRes().mGParamList->getAttack()->mGuardBreakPower.ref(), 0x1e,
        0xffffffff, false, 1,
        mActor->getParam()->getRes().mGParamList->getAttack()->mPowerForPlayer.ref());
}

int Explode::getAttackAttr() {
    int attr = 0;
    switch (*mAttackIntensity_s) {
    case 1:
        attr = 1;
        break;
    case 2:
        attr = 2;
        break;
    case 3:
        attr = 4;
        break;
    default:
        break;
    }

    if (*mIsDamageGuarantee_s)
        attr |= 0x10000000;
    return attr;
}

}  // namespace uking::action
