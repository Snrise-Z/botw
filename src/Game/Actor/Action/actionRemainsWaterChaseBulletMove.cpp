#include "Game/Actor/Action/actionRemainsWaterChaseBulletMove.h"

#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

// NON_MATCHING: the two inlined core-id temporaries are assigned to the opposite stack slots;
// the instructions, the control flow and the called functions are otherwise identical.
void lerpVec3FrameRateIndependent(sead::Vector3f* from, const sead::Vector3f* to, f32 t) {
    if ((from->x == 0.0f && from->y == 0.0f && from->z == 0.0f) ||
        (to->x == 0.0f && to->y == 0.0f && to->z == 0.0f)) {
        ksys::VFR::lerp(from, *to, t);
    } else {
        ksys::util::slerpVec3(from, to, ksys::VFR::getLerpFactor(t));
    }
}

RemainsWaterChaseBulletMove::RemainsWaterChaseBulletMove(const InitArg& arg)
    : RemainsWaterBulletAction(arg), mWeakTimer(mActor, 0.0f, 0.0f),
      mTargetOffset(0.0f, 1.0f, 0.0f) {}

RemainsWaterChaseBulletMove::~RemainsWaterChaseBulletMove() = default;

bool RemainsWaterChaseBulletMove::init_(sead::Heap* heap) {
    return RemainsWaterBulletAction::init_(heap);
}

void RemainsWaterChaseBulletMove::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mWeakChaseTimer_s > 0.0f) {
        mIsWeakChase = true;
        mWeakTimer.reset(*mWeakChaseTimer_s, -1.0f);
    } else {
        mIsWeakChase = false;
    }

    RemainsWaterBulletAction::enter_(params);

    mTargetOffset = *mBaseTargetOffset_s;

    mTargetOffset.x += mBaseTargetRandOffset_s->x * sead::GlobalRandom::instance()->getF32();
    mTargetOffset.y += mBaseTargetRandOffset_s->y * sead::GlobalRandom::instance()->getF32();
    mTargetOffset.z += mBaseTargetRandOffset_s->z * sead::GlobalRandom::instance()->getF32();
}

void RemainsWaterChaseBulletMove::leave_() {
    RemainsWaterBulletAction::leave_();
}

void RemainsWaterChaseBulletMove::loadParams_() {
    RemainsWaterBulletAction::loadParams_();
    getStaticParam(&mBaseChaseSpd_s, "BaseChaseSpd");
    getStaticParam(&mMaxChaseSpd_s, "MaxChaseSpd");
    getStaticParam(&mChaseSpdRate_s, "ChaseSpdRate");
    getStaticParam(&mChaseAngleRate_s, "ChaseAngleRate");
    getStaticParam(&mDepthOffset_s, "DepthOffset");
    getStaticParam(&mMaxPredictFrame_s, "MaxPredictFrame");
    getStaticParam(&mMinPredictFrame_s, "MinPredictFrame");
    getStaticParam(&mStartPredictDist_s, "StartPredictDist");
    getStaticParam(&mEndPredictDist_s, "EndPredictDist");
    getStaticParam(&mWeakChaseTimer_s, "WeakChaseTimer");
    getStaticParam(&mBaseTargetOffset_s, "BaseTargetOffset");
    getStaticParam(&mBaseTargetRandOffset_s, "BaseTargetRandOffset");
    getMapUnitParam(&mRemainsWaterBulletAngle_m, "RemainsWaterBulletAngle");
    getMapUnitParam(&mRemainsWaterBulletOffset_m, "RemainsWaterBulletOffset");
}

void RemainsWaterChaseBulletMove::calc_() {
    RemainsWaterBulletAction::calc_();

    if (!mIsWeakChase)
        return;

    mWeakTimer.update();
    if (mWeakTimer.getValue() <= sead::Mathf::epsilon())
        mIsWeakChase = false;
}

void RemainsWaterChaseBulletMove::updateChaseVelocity() {
    auto* body = mActor->getMainBody();
    if (!body)
        return;
    if (!body->isAddedToWorld())
        return;

    sead::Vector3f velocity;
    if (!updateChaseVelocityTowardPlayer(&velocity))
        return;

    body->setLinearVelocity(velocity);
}

// NON_MATCHING: register allocation and stack slot assignment differ (one extra callee-saved
// double register is used); the operations performed and the functions called are the same.
bool RemainsWaterChaseBulletMove::updateChaseVelocityTowardPlayer(sead::Vector3f* velocity) {
    ksys::act::ActorLinkConstDataAccess player;
    if (!uking::act::PlayerInfo::getPlayerMaybe(&player))
        return false;

    const sead::Vector3f& player_vel = ksys::act::acc::getVelocity(player);
    const f32 player_speed =
        sead::Mathf::sqrt(sead::Mathf::square(player_vel.x) + sead::Mathf::square(player_vel.z));

    auto* body = mActor->getMainBody();
    if (!body)
        return false;

    sead::Vector3f body_vel;
    body->getLinearVelocity(&body_vel);
    if (body_vel.isNan())
        return false;

    body_vel *= 1.0f / 30.0f;

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

    sead::Vector3f target_pos;
    if (!calcChaseTargetPos(&target_pos))
        return false;

    sead::Vector3f dir = target_pos - actor_pos;
    dir.normalize();

    f32 chase_angle_rate = *mChaseAngleRate_s;
    if (mIsWeakChase) {
        const f32 ratio =
            sead::Mathf::clamp(mWeakTimer.getValue() / *mWeakChaseTimer_s, 0.0f, 0.99f);
        chase_angle_rate *= 1.0f - ratio;
    }

    f32 speed = 0.0f;
    if (body_vel != sead::Vector3f(0.0f, 0.0f, 0.0f)) {
        speed = body_vel.normalize();
        lerpVec3FrameRateIndependent(&body_vel, &dir, chase_angle_rate);
    } else {
        body_vel = dir;
    }

    f32 chase_speed = player_speed + *mBaseChaseSpd_s;
    chase_speed = sead::Mathf::clampMax(chase_speed, *mMaxChaseSpd_s);

    const f32 diff = sead::Mathf::abs(chase_speed - speed);
    ksys::VFR::lerp(&speed, chase_speed, *mChaseSpdRate_s, diff * 0.3, diff * 0.1);

    body_vel *= speed;
    *velocity = body_vel * 30.0f;
    return true;
}

// NON_MATCHING: register allocation, stack slot assignment and instruction scheduling differ
// (the direction components are held in different callee-saved registers and the target-position
// and distance computations are interleaved in a different order); the operations performed and
// the functions called are the same.
bool RemainsWaterChaseBulletMove::calcChaseTargetPos(sead::Vector3f* pos) {
    if (!pos)
        return false;

    *pos = mActor->getMtx().getTranslation();

    auto* bullet = sead::DynamicCast<uking::act::Bullet>(mActor);
    if (!bullet)
        return false;

    ksys::act::ActorLinkConstDataAccess player;
    if (!uking::act::PlayerInfo::getPlayerMaybe(&player))
        return false;

    ksys::act::ActorLinkConstDataAccess linked;
    if (!ksys::act::acquireActor(&bullet->mLinkedActorLink, &linked))
        return false;

    const sead::Matrix34f& player_mtx = player.getActorMtx();
    const sead::Vector3f bullet_pos = bullet->getMtx().getTranslation();
    const sead::Matrix34f& linked_mtx = linked.getActorMtx();

    const sead::Vector3f& player_pos = player_mtx.getTranslation();
    const sead::Vector3f& linked_pos = linked_mtx.getTranslation();

    sead::Vector3f dir;
    dir.x = player_pos.x - linked_pos.x;
    dir.y = 0.0f;
    dir.z = player_pos.z - linked_pos.z;

    sead::Vector3f offset = mTargetOffset;
    offset.rotate(player_mtx);

    dir.normalize();

    // The direction perpendicular to `dir` in the XZ plane.
    sead::Matrix33f rot;
    rot.makeR(sead::Vector3f(0.0f, sead::Mathf::pi() / 2.0f, 0.0f));
    sead::Vector3f perp = dir;
    perp.mul(rot);

    sead::Vector3f predict_vel = ksys::act::acc::getVelocity(player);
    const f32 player_speed =
        sead::Mathf::sqrt(sead::Mathf::square(predict_vel.x) + sead::Mathf::square(predict_vel.z));
    if (player_speed > 0.0f) {
        sead::Vector3f axis;
        f32 angle;
        ksys::util::calcRotationAxisAndAngle(&axis, &angle, perp, predict_vel, sead::Vector3f::ey);
        predict_vel = perp * (sead::Mathf::cos(angle * axis.y) * player_speed);
    }

    sead::Vector3f target = player_pos;
    // Offset the aim point along the horizontal chase direction.
    target.y += dir.y * *mDepthOffset_s;
    target.x += dir.x * *mDepthOffset_s;
    target.z += dir.z * *mDepthOffset_s;
    target += offset;

    const f32 dist = sead::Mathf::sqrt(sead::Mathf::square(bullet_pos.x - player_pos.x) +
                                       sead::Mathf::square(bullet_pos.z - player_pos.z));
    const f32 end_dist = *mEndPredictDist_s;
    const f32 clamped = sead::Mathf::clamp(dist, end_dist, *mStartPredictDist_s);
    const f32 ratio = (clamped - end_dist) / (*mStartPredictDist_s - end_dist);
    const f32 frame = sead::Mathf::lerp(*mMinPredictFrame_s, *mMaxPredictFrame_s, ratio);

    *pos = target;
    *pos += predict_vel * frame;
    return true;
}

}  // namespace uking::action
