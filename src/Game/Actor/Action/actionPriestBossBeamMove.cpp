#include "Game/Actor/Action/actionPriestBossBeamMove.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/System/actAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/Shape/physListShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physSphereShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyListShape.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

PriestBossBeamMove::PriestBossBeamMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

PriestBossBeamMove::~PriestBossBeamMove() = default;

bool PriestBossBeamMove::init_(sead::Heap* heap) {
    auto* actor = mActor;
    mMainBody = actor->getMainBody();
    mAtkBody = actor->findPhysicsBodyByName("Atk", "AtkBody");
    mExplodeBody = actor->findPhysicsBodyByName("Atk", "AtkExplode");
    if (!mMainBody || !mAtkBody || !mExplodeBody)
        return false;

    mMainBody->enableContactLayer(ksys::phys::ContactLayer::EntityNPC);
    mMainBody->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
    if (auto* body = sead::DynamicCast<ksys::phys::ListShapeRigidBody>(mMainBody)) {
        auto* list = body->getListShape();
        auto* shape = list ? list->getShape(0) : nullptr;
        if (auto* sphere = sead::DynamicCast<ksys::phys::SphereShape>(shape))
            mSphereRadius = sphere->mRadius;
    }
    return true;
}

void PriestBossBeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    mMoveDir = actor->getVelocity();
    mSpeed = mMoveDir.normalize() * 30.0f;
    mContactWaitFrames = 0;
    mHadAttackInfo = false;
    mIsDeflected = false;
    mIsReflected = false;
    mHasContact = false;
    mExplodeBodyStopped = false;

    // Resolve the parent on the current child, keeping the launch actor for the pose and attack.
    auto* child = mActor;
    if (auto* owner = sead::DynamicCast<ksys::act::Actor>(child->getConnectedCalcParent())) {
        owner->getMtx().getTranslation(mOwnerPos);
        child->resetConnectedCalcParent(false);
    } else {
        child->getMtx().getTranslation(mOwnerPos);
    }

    mStartMtx = actor->getMtx();
    mMainBody->setTransform(mStartMtx);
    mAtkBody->setTransform(mStartMtx);
    mExplodeBody->setTransform(mStartMtx);
    const auto velocity = mMoveDir * mSpeed;
    mMainBody->setLinearVelocity(velocity);
    mMainBody->setGravityFactor(0.0f);
    mAtkBody->setLinearVelocity(velocity);
    mExplodeBody->setLinearVelocity(velocity);

    if (auto* sensor = act::getActorAttackSensor(actor)) {
        const s32 power = *mAttackPower_m;
        const auto* attack = actor->getParam()->getRes().mGParamList->getAttack();
        sensor->setAttackParams(0.0f, 0x1000, 2, power, attack->mImpulseLarge.ref(),
                                attack->mGuardBreakPower.ref(), *mShieldDamage_s, -1, false,
                                *mAtMinDamage_s, *mAttackPowerForPlayer_m);
    }
    if (mMainBody->getContactPointInfo()) {
        mMainBody->getContactPointInfo()->subscribeLayer(ksys::phys::ContactLayer::EntityPlayer);
        mMainBody->getContactPointInfo()->subscribeLayer(ksys::phys::ContactLayer::EntityNPC);
    }
    mAtkBody->enableContactLayer(ksys::phys::ContactLayer::SensorEnemy);
    mFlags.reset(Flag::Changeable);
}

void PriestBossBeamMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void PriestBossBeamMove::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mShieldDamage_s, "ShieldDamage");
    getStaticParam(&mContactWaitFrame_s, "ContactWaitFrame");
    getStaticParam(&mReflectDeccel_s, "ReflectDeccel");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

void PriestBossBeamMove::calc_() {
    ksys::act::ai::Action::calc_();
}

inline void PriestBossBeamMove::redirectBodies(const act::AttackInfo* info) {
    const bool use_contact = mHasContact || !info;
    const auto& position = use_contact ? mContactPos : info->mPosition;
    sead::Matrix34f mtx;
    ksys::util::makeDirMtx(mtx, mMoveDir, sead::Vector3f::ey, position, false);
    mMainBody->setTransform(mtx);
    mAtkBody->setTransform(mtx);
    mExplodeBody->setTransform(mtx);

    const auto velocity = mMoveDir * mSpeed;
    mMainBody->setLinearVelocity(velocity);
    mAtkBody->setLinearVelocity(velocity);
    mExplodeBody->setLinearVelocity(velocity);
}

void PriestBossBeamMove::reflectTowardsOwner(const act::AttackInfo* info) {
    const auto position = mActor->getMtx().getTranslation();
    auto to_owner = mOwnerPos + *mPosOffset_m - position;
    to_owner.normalize();
    mMoveDir.setScale(to_owner, mMoveDir.length());
    mSpeed *= *mReflectDeccel_s;

    mAtkBody->setContactLayer(ksys::phys::ContactLayer::SensorAttackPlayer);
    mAtkBody->setSystemGroupHandler(nullptr);
    redirectBodies(info);
    mAtkBody->disableContactLayer(ksys::phys::ContactLayer::SensorEnemy);
    if (mMainBody->getContactPointInfo()) {
        mMainBody->getContactPointInfo()->unsubscribeLayer(ksys::phys::ContactLayer::EntityNPC);
        mMainBody->getContactPointInfo()->unsubscribeLayer(ksys::phys::ContactLayer::EntityPlayer);
    }
    mIsDeflected = true;
    mIsReflected = true;
    mHasContact = false;
}

void PriestBossBeamMove::deflectRandomly(const act::AttackInfo* info) {
    const f32 turn = (sead::GlobalRandom::instance()->getF32() * 0.25f + 0.5f) * sead::Mathf::pi();
    const f32 angle = turn * (s32(sead::GlobalRandom::instance()->getU32() & 2) - 1);
    sead::Matrix33f rotation;
    rotation.makeR({0.0f, angle, 0.0f});

    mMoveDir.y = 0.0f;
    mMoveDir.normalize();
    mMoveDir.y = -0.05f;
    mMoveDir.mul(rotation);
    mMoveDir.normalize();
    mSpeed *= *mReflectDeccel_s;

    redirectBodies(info);
    if (mMainBody->getContactPointInfo()) {
        mMainBody->getContactPointInfo()->unsubscribeLayer(ksys::phys::ContactLayer::EntityNPC);
        mMainBody->getContactPointInfo()->unsubscribeLayer(ksys::phys::ContactLayer::EntityPlayer);
    }
    mAtkBody->disableContactLayer(ksys::phys::ContactLayer::SensorEnemy);
    mIsDeflected = true;
    mHasContact = false;
}

void PriestBossBeamMove::warpBodiesAndStop(const sead::Vector3f& position) {
    sead::Matrix34f mtx;
    mMainBody->getTransform(&mtx);
    if (position != sead::Vector3f::zero) {
        mtx.setTranslation(position);
        mMainBody->setTransform(mtx);
        mAtkBody->setTransform(mtx);
        mExplodeBody->setTransform(mtx);
    }
    mMainBody->setLinearVelocity(sead::Vector3f::zero);
    mAtkBody->setLinearVelocity(sead::Vector3f::zero);
    mExplodeBody->setLinearVelocity(sead::Vector3f::zero);
}

bool PriestBossBeamMove::isFinished() const {
    auto* actor = mActor;
    if (act::hasAttackInfo(actor)) {
        const auto* info = act::getAttackInfo(actor, 0);
        if (info && (info->mFlags & 0xb))
            return ksys::act::ai::ActionBase::isFinished();
    }
    if (mHadAttackInfo)
        return ksys::act::ai::ActionBase::isFinished();
    if (!mHasContact || !ksys::act::ai::ActionBase::isFinished())
        return false;

    if (!mExplodeBodyStopped) {
        sead::Matrix34f mtx;
        mMainBody->getTransform(&mtx);
        mExplodeBody->setTransform(mtx);
        mExplodeBody->setLinearVelocity(sead::Vector3f::zero);
        mExplodeBodyStopped = true;
    }
    return true;
}

}  // namespace uking::action
