#include "Game/Actor/Action/actionBombExplode.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

BombExplode::BombExplode(const InitArg& arg) : ActionEx(arg) {}

BombExplode::~BombExplode() = default;

void BombExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);

    if (auto* body = mActor->getMainBody()) {
        body->setContactLayerAndGroundHit(ksys::phys::ContactLayer::EntityNoHit,
                                          ksys::phys::GroundHit::HitAll);
        body->changeMotionType(ksys::phys::MotionType::Keyframed);
        body->setLinearVelocity(sead::Vector3f::zero);
        body->setAngularVelocity(sead::Vector3f::zero);
    }

    if (auto* body_set = mActor->getPhysics()->findBodyGroupByName(uking::act::getStr_Tgt())) {
        const s32 num_bodies = body_set->getRigidBodies().size();
        for (s32 i = 0; i < num_bodies; ++i) {
            auto* body = body_set->getRigidBodies()[i];
            if (auto* contact_point_info = body->getContactPointInfo())
                contact_point_info->clearLayers();
        }
    }

    ksys::act::disableAllAttClients(mActor);
    playAS("Explode", false, 0, 0, -1.0f);
    mTimer.reset(static_cast<f32>(*mExplodeTime_s));

    if (auto* body_set = mActor->getPhysics()->findBodyGroupByName(uking::act::getStr_Atk())) {
        const s32 body_idx = body_set->findBodyIndexByHavokName("AtkExplode");
        if (body_idx >= 0) {
            mAtkBody =
                sead::DynamicCast<ksys::phys::SphereRigidBody>(body_set->getRigidBody(body_idx));

            if (mAtkBody) {
                auto* sensor = uking::act::getActorAttackSensor(mActor);
                const auto* attack = mActor->getParam()->getRes().mGParamList->getAttack();
                sensor->setAttackParams(2.0f, 0x10, 0x4, attack->mPower.ref(),
                                        attack->mImpulse.ref(), attack->mGuardBreakPower.ref(),
                                        0x1e, 0xffffffff, true, 1, attack->mPowerForPlayer.ref());

                mTargetRadius = mAtkBody->getRadius();
                const s32 size_up_time = *mSizeUpTime_s;
                mRadiusRate = mTargetRadius;
                if (size_up_time != 0)
                    mRadiusRate = mTargetRadius / static_cast<f32>(size_up_time);

                mAtkBody->setTransform(mActor->getMtx(),
                                       ksys::phys::PropagateToLinkedMotions(true));
                mCurrentRadius = 0.001f;
                mAtkBody->setRadius(mCurrentRadius);
                uking::act::addAttackRigidBodyToWorld(mAtkBody, nullptr);
            }
        }
    }

    mActor->setFlag(ksys::act::Actor::ActorFlag::IsReserved, true);
}

void BombExplode::leave_() {
    mActor->setFlag(ksys::act::Actor::ActorFlag::IsReserved, false);

    if (mAtkBody) {
        uking::act::removeAttackRigidBodyFromWorld(mAtkBody);
        mAtkBody = nullptr;
    }
}

void BombExplode::loadParams_() {
    if (!mActor->getParam())
        return;

    getStaticParam(&mSizeUpTime_s, "SizeUpTime");
    getStaticParam(&mExplodeTime_s, "ExplodeTime");
    getStaticParam(&mShockPower_s, "ShockPower");
    getStaticParam(&mUseDefaultEffect_s, "UseDefaultEffect");
}

void BombExplode::calc_() {
    if (!mAtkBody) {
        setFailed();
        return;
    }

    mActor->refreshState();

    if (mTimer.value <= sead::Mathf::epsilon()) {
        if (mAtkBody)
            uking::act::removeAttackRigidBodyFromWorld(mAtkBody);

        auto* actor = mActor;
        if (actor) {
            setFinished();
            if (actor->getConnectedCalcParent())
                actor->resetConnectedCalcParent(false);
        }
        return;
    }

    mTimer.update();

    const f32 step = mRadiusRate * ksys::VFR::instance()->getDeltaFrame();
    sead::Mathf::chase(&mCurrentRadius, mTargetRadius, step);
    mAtkBody->setRadius(mCurrentRadius);
}

}  // namespace uking::action
