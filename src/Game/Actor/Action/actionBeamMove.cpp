#include "Game/Actor/Action/actionBeamMove.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/System/actAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

BeamMove::BeamMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BeamMove::~BeamMove() = default;

bool BeamMove::init_(sead::Heap* heap) {
    mMainBody = mActor->getMainBody();
    mAtkBody = mActor->findPhysicsBodyByName("Atk", "AtkBody");
    mExplodeBody = mActor->findPhysicsBodyByName("Atk", "AtkExplode");

    if (!mMainBody || !mAtkBody)
        return false;

    mMainBody->enableContactLayer(ksys::phys::ContactLayer::EntityNPC);
    mMainBody->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
    return true;
}

void BeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    initMoveDirAndSpeed();

    mIsDeflected = false;
    mIsReflected = false;
    mStoppedAtHitPos = false;
    mExplodeBodyStopped = false;
    mForceExplodeFrame = 0;

    const sead::Matrix34f mtx = mActor->getMtx();
    mMainBody->setTransform(mtx);
    mAtkBody->setTransform(mtx);

    const sead::Vector3f velocity = mMoveDir * mSpeed;
    mMainBody->setLinearVelocity(velocity);
    mMainBody->setGravityFactor(0.0f);
    mAtkBody->setLinearVelocity(velocity);
    if (mExplodeBody) {
        mExplodeBody->setTransform(mtx);
        mExplodeBody->setLinearVelocity(velocity);
    }

    if (uking::act::getActorAttackSensor(mActor)) {
        auto* sensor = uking::act::getActorAttackSensor(mActor);
        const u32 attack_attr = getAttackAttr();
        const s32 attack_power = getAttackPower();
        const auto* attack = mActor->getParam()->getRes().mGParamList->getAttack();
        sensor->setAttackParams(0.0f, 0x1000, attack_attr, attack_power,
                                attack->mImpulseLarge.ref(), attack->mGuardBreakPower.ref(),
                                *mShieldDamage_s, -1, false, *mAtMinDamage_s,
                                getAttackPowerForPlayer());
    }

    if (auto* contact = mMainBody->getContactPointInfo())
        contact->subscribeLayer(ksys::phys::ContactLayer::EntityNPC);

    mFlags.reset(Flag::Changeable);
}

void BeamMove::leave_() {
    ksys::act::ai::Action::leave_();
}

// NON_MATCHING: the original folds the comparison against end() into an index comparison;
// this code constructs the end() iterator because the library constructor is not inlined.
bool BeamMove::isFinished() const {
    if (uking::act::hasAttackInfo(mActor)) {
        const auto* info = uking::act::getAttackInfo(mActor, 0);
        // Any guard-related hit: guarded, parried or reflected by a beam.
        if (info->mFlags & 0xb)
            return ksys::act::ai::ActionBase::isFinished();
    }

    auto* contact = mMainBody->getContactPointInfo();
    const bool is_in_contact =
        contact && contact->getNumContactPoints() != 0 && contact->begin() != contact->end();
    if (!is_in_contact && !ksys::act::ai::ActionBase::isFinished())
        return false;

    if (mExplodeBodyStopped)
        return true;

    if (mExplodeBody) {
        sead::Matrix34f mtx;
        mMainBody->getTransform(&mtx);
        mExplodeBody->setTransform(mtx);
        mExplodeBody->setLinearVelocity(sead::Vector3f::zero);
    }

    mExplodeBodyStopped = true;
    return true;
}

void BeamMove::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mShieldDamage_s, "ShieldDamage");
    getStaticParam(&mForceExplodeFrame_s, "ForceExplodeFrame");
    getAITreeVariable(&mIsReflectThrownBullet_a, "IsReflectThrownBullet");
}

// NON_MATCHING: the original build folds the iterator comparison against end() into an index
// comparison and performs the contact point check twice, before and inside the branch that
// stops the beam; this version constructs the end() iterator and checks once. The state flag
// is also cleared before branching to the epilogue instead of after the branch, and the
// registers used for the deflection arithmetic are allocated differently. The calls, values
// and conditions are the same.
void BeamMove::calc_() {
    if (!mMainBody || !mAtkBody) {
        setFailed();
        return;
    }

    if (uking::act::hasAttackInfo(mActor)) {
        auto* info = uking::act::getAttackInfo(mActor, 0);

        if (shouldReflect(info)) {
            reflect(info);
            mStoppedAtHitPos = false;
            return;
        }

        if (shouldDeflect(info)) {
            // Deflect the beam in a random direction, tilted slightly downwards.
            const f32 angle =
                (sead::GlobalRandom::instance()->getF32() * 0.25f + 0.5f) * sead::Mathf::pi() *
                static_cast<f32>(static_cast<s32>(sead::GlobalRandom::instance()->getU32() & 2) -
                                 1);
            const f32 s = sead::Mathf::sin(angle);
            const f32 c = sead::Mathf::cos(angle);

            mMoveDir.y = 0.0f;
            mMoveDir.normalize();

            const sead::Vector3f dir = mMoveDir;
            mMoveDir.x = c * dir.x - s * dir.y * 0.05f + (s + dir.y) * dir.z;
            mMoveDir.y = c * dir.y * dir.x - (s * dir.y * dir.y + 1.0f) * 0.05f + s * dir.y * dir.z;
            mMoveDir.z = c * dir.y * -0.05f - s * dir.x + c * dir.z;
            mMoveDir.normalize();

            mSpeed *= 0.3f;

            sead::Matrix34f mtx;
            ksys::util::makeDirMtx(mtx, mMoveDir, sead::Vector3f::ey, info->mPosition, false);
            mMainBody->setTransform(mtx);
            mAtkBody->setTransform(mtx);

            const sead::Vector3f velocity = mMoveDir * mSpeed;
            mMainBody->setLinearVelocity(velocity);
            mAtkBody->setLinearVelocity(velocity);
            if (mExplodeBody) {
                mExplodeBody->setTransform(mtx);
                mExplodeBody->setLinearVelocity(velocity);
            }

            if (mMainBody->getContactPointInfo()) {
                mMainBody->getContactPointInfo()->unsubscribeLayer(
                    ksys::phys::ContactLayer::EntityNPC);
                mMainBody->getContactPointInfo()->unsubscribeLayer(
                    ksys::phys::ContactLayer::EntityPlayer);
            }

            mIsDeflected = true;
            mStoppedAtHitPos = false;
            return;
        }

        stopAtHitPos(&info->mPosition);
        return;
    }

    // The beam did not hit anything it can attack; stop it if its main body touches something.
    if (auto* contact = mMainBody->getContactPointInfo()) {
        if (contact->getNumContactPoints() != 0 && contact->begin() != contact->end()) {
            sead::Vector3f pos;
            contact->begin().getPointPosition(&pos,
                                              ksys::phys::ContactPointInfo::Iterator::Point::BodyA);

            sead::Matrix34f mtx;
            mMainBody->getTransform(&mtx);
            mtx.setTranslation(pos);
            mMainBody->setTransform(mtx);
            mAtkBody->setTransform(mtx);
            mMainBody->setLinearVelocity(sead::Vector3f::zero);
            mAtkBody->setLinearVelocity(sead::Vector3f::zero);
            if (mExplodeBody) {
                mExplodeBody->setTransform(mtx);
                mExplodeBody->setLinearVelocity(sead::Vector3f::zero);
            }
            setFinished();
            return;
        }
    }

    setBeamLinearVelocity();
}

bool BeamMove::shouldReflect(const uking::act::AttackInfo* info) {
    return (info->mFlags & 0xa) != 0;
}

void BeamMove::reflect(uking::act::AttackInfo* info) {
    if (!info)
        return;

    getReflectDir(&mMoveDir);
    mSpeed *= getReflectSpeedScale();

    mAtkBody->setContactLayer(ksys::phys::ContactLayer::SensorAttackPlayer);
    mAtkBody->setSystemGroupHandler(nullptr);

    sead::Matrix34f mtx;
    ksys::util::makeDirMtx(mtx, mMoveDir, sead::Vector3f::ey, info->mPosition, false);
    mMainBody->setTransform(mtx);
    mAtkBody->setTransform(mtx);

    const sead::Vector3f velocity = mMoveDir * mSpeed;
    mMainBody->setLinearVelocity(velocity);
    mAtkBody->setLinearVelocity(velocity);
    if (mExplodeBody) {
        mExplodeBody->setTransform(mtx);
        mExplodeBody->setLinearVelocity(velocity);
    }

    if (mMainBody->getContactPointInfo()) {
        mMainBody->getContactPointInfo()->unsubscribeLayer(ksys::phys::ContactLayer::EntityNPC);
        mMainBody->getContactPointInfo()->unsubscribeLayer(ksys::phys::ContactLayer::EntityPlayer);
    }

    mIsDeflected = true;
    mIsReflected = true;
    *mIsReflectThrownBullet_a = true;
}

bool BeamMove::shouldDeflect(const uking::act::AttackInfo* info) {
    return (info->mFlags & 1) != 0;
}

void BeamMove::getReflectDir(sead::Vector3f* dir) {
    *dir = -mMoveDir;
}

f32 BeamMove::getReflectSpeedScale() {
    return 0.3f;
}

bool BeamMove::checkRayCastHitAndStop() {
    if (mStoppedAtHitPos)
        return false;

    sead::Vector3f hit_pos;
    if (!rayCastMoveSegment(&hit_pos))
        return false;

    mStoppedAtHitPos = true;

    sead::Matrix34f mtx;
    mMainBody->getTransform(&mtx);
    mtx.setTranslation(hit_pos);
    mMainBody->changePositionAndRotation(mtx);
    mAtkBody->changePositionAndRotation(mtx);
    if (mExplodeBody)
        mExplodeBody->changePositionAndRotation(mtx);
    return true;
}

void BeamMove::stopAtHitPos(const sead::Vector3f* pos) {
    if (!pos)
        return;

    sead::Matrix34f mtx;
    mMainBody->getTransform(&mtx);
    mtx.setTranslation(*pos);
    mMainBody->setTransform(mtx);
    mAtkBody->setTransform(mtx);
    mMainBody->setLinearVelocity(sead::Vector3f::zero);
    mAtkBody->setLinearVelocity(sead::Vector3f::zero);
    if (mExplodeBody) {
        mExplodeBody->setTransform(mtx);
        mExplodeBody->setLinearVelocity(sead::Vector3f::zero);
    }
    setFinished();
}

// NON_MATCHING: codegen differences only. The velocity scaling and the end point arithmetic are
// scheduled differently (components are loaded, multiplied and stored one at a time instead of
// as whole vectors) and the copy of the hit position goes through a pointer to the vector's
// last component. The calls, values and conditions match.
bool BeamMove::rayCastMoveSegment(sead::Vector3f* out) {
    auto* body = mActor->getMainBody();
    if (!body)
        return false;

    sead::Vector3f start;
    body->getPosition(&start);

    sead::Vector3f delta;
    body->getLinearVelocity(&delta);
    delta *= 1.0f / 30.0f;
    delta *= ksys::VFR::instance()->getDeltaFrame();

    const f32 length = delta.length();
    sead::Vector3f dir = delta;
    dir.normalize();

    // The segment starts at the body and extends by the distance it moves this frame.
    sead::Vector3f end = start + delta;
    end.setScaleAdd(length, dir, end);

    auto* physics = mActor->getPhysics();
    if (!physics)
        return false;

    sead::Vector3f normal = sead::Vector3f::ey;
    bool hit = false;

    {
        // Cast against the ground and trees.
        ksys::phys::RayCastBodyQuery query(physics->getSystemGroupHandler(0),
                                           ksys::phys::GroundHit::Arrow);
        query.setStartAndEnd(start, end);
        query.enableLayer(ksys::phys::ContactLayer::EntityGround);
        query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
        query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
        query.enableLayer(ksys::phys::ContactLayer::EntityTree);
        query.worldRayCast(ksys::phys::ContactLayerType::Entity);
        if (query.hasHit()) {
            sead::Vector3f hit_pos;
            query.getHitPosition(&hit_pos);
            *out = hit_pos;
            query.getHitNormal(&normal);
            hit = true;
        }
    }

    {
        // Cast against the actors the beam can hit, using the sensor layers.
        ksys::phys::RayCastBodyQuery query(physics->getSystemGroupHandler(1),
                                           ksys::phys::GroundHit::Arrow);
        query.setStartAndEnd(start, end);
        query.enableLayer(ksys::phys::ContactLayer::SensorNPC);
        query.enableLayer(ksys::phys::ContactLayer::SensorHorse);
        query.enableLayer(ksys::phys::ContactLayer::SensorObject);
        query.enableLayer(ksys::phys::ContactLayer::SensorTree);
        query.enableLayer(ksys::phys::ContactLayer::SensorRope);
        if (*mIsReflectThrownBullet_a)
            query.enableLayer(ksys::phys::ContactLayer::SensorEnemy);
        else
            query.enableLayer(ksys::phys::ContactLayer::SensorPlayer);
        query.worldRayCast(ksys::phys::ContactLayerType::Sensor);
        if (query.hasHit()) {
            sead::Vector3f hit_pos;
            query.getHitPosition(&hit_pos);
            // Prefer the hit that is closer to where the beam started.
            if (!hit || sead::Mathf::sqrt(ksys::util::sqXZDistance(start, *out)) >=
                            sead::Mathf::sqrt(ksys::util::sqXZDistance(start, hit_pos))) {
                *out = hit_pos;
                query.getHitNormal(&normal);
            }
            hit = true;
        }
    }

    return hit;
}

void BeamMove::initMoveDirAndSpeed() {
    mMoveDir = mActor->getVelocity();
    const f32 length = mMoveDir.normalize();
    mSpeed = length * 30.0f;
}

s32 BeamMove::getAttackPower() {
    return mActor->getParam()->getRes().mGParamList->getAttack()->mPower.ref();
}

s32 BeamMove::getAttackPowerForPlayer() {
    return mActor->getParam()->getRes().mGParamList->getAttack()->mPowerForPlayer.ref();
}

u32 BeamMove::getAttackAttr() {
    return 2;
}

void BeamMove::setBeamLinearVelocity() {
    const sead::Vector3f velocity = mMoveDir * mSpeed;
    mMainBody->setLinearVelocity(velocity);
    mAtkBody->setLinearVelocity(velocity);
}

}  // namespace uking::action
