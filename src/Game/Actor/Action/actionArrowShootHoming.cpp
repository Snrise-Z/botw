#include "Game/Actor/Action/actionArrowShootHoming.h"
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

ArrowShootHoming::ArrowShootHoming(const InitArg& arg) : ArrowShootMove(arg) {}

ArrowShootHoming::~ArrowShootHoming() = default;

void ArrowShootHoming::enter_(ksys::act::ai::InlineParamPack* params) {
    ArrowShootMove::enter_(params);

    mHomingAimDir = mAimDir;
    mState = State::Homing;

    if (!mTargetActor_d->hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(mTargetActor_d, &access);

    // Store the homing target position in the target actor's local space so that the arrow keeps
    // tracking it as the target actor moves.
    const sead::Matrix34f targetMtx = access.getActorMtx();
    sead::Matrix34f invTargetMtx;
    invTargetMtx.setInverse(targetMtx);

    sead::Matrix34f targetPosMtx = getActor()->getMtx();
    targetPosMtx.setTranslation(*mHomingTargetPos_d);

    mHomingTargetMtx = invTargetMtx * targetPosMtx;
}

void ArrowShootHoming::loadParams_() {
    ArrowShootMove::loadParams_();
    getStaticParam(&mSubAngMax_s, "SubAngMax");
    getStaticParam(&mHomingRate_s, "HomingRate");
    getStaticParam(&mNearDist_s, "NearDist");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getDynamicParam(&mHomingTargetPos_d, "HomingTargetPos");
}

void ArrowShootHoming::calc_() {
    ArrowShootMove::calc_();
}

// NON_MATCHING: two of the target velocity's components are held in different general-purpose
// registers, and the matrix product's zero constant and its broadcast of the first row's
// translation element are scheduled in the opposite order and in different vector registers.
// Both functions have the same size and otherwise identical code.
void ArrowShootHoming::calcAimDir(sead::Vector3f* out) {
    switch (mState) {
    case State::Homing: {
        if (!mTargetActor_d || !mTargetActor_d->hasProc()) {
            *out = mHomingAimDir;
            mState = State::Abandoned;
            return;
        }

        ksys::act::ActorLinkConstDataAccess access;
        ksys::act::acquireActor(mTargetActor_d, &access);

        sead::Matrix34f mtx = access.getActorMtx() * mHomingTargetMtx;

        // An enemy that is moving sideways relative to the arrow's aim is too hard to track.
        if (!isTargetRidingPlayerMoving() && ksys::act::isEnemyProfile(mTargetActor_d)) {
            sead::Vector3f velocity;
            velocity = ksys::act::acc::getVelocity(access);
            const f32 speed = velocity.normalize();
            if (speed >= 0.2f) {
                const f32 dot = velocity.dot(mHomingAimDir);
                const f32 angle = sead::Mathf::acos(sead::Mathf::clamp(dot, -1.0f, 1.0f));
                if (angle > sead::Mathf::pi() / 4.0f && angle < sead::Mathf::pi() * 0.75f) {
                    *out = mHomingAimDir;
                    mState = State::Abandoned;
                    return;
                }
            }
        }

        sead::Vector3f dir = mtx.getTranslation() - getActor()->getMtx().getTranslation();
        const f32 dist = dir.normalize();

        const f32 dot = dir.dot(mHomingAimDir);
        const f32 angle = sead::Mathf::acos(sead::Mathf::clamp(dot, -1.0f, 1.0f));

        if (angle >= sead::Mathf::piHalf() && dist <= *mNearDist_s) {
            *out = mHomingAimDir;
            mState = State::Abandoned;
            return;
        }

        if (dist > *mNearDist_s && angle > *mSubAngMax_s) {
            *out = mHomingAimDir;
            mState = State::Abandoned;
            return;
        }

        ksys::VFR::chaseVec(&mHomingAimDir, dir, *mHomingRate_s);
        mHomingAimDir.normalize();
        *out = mHomingAimDir;
        return;
    }
    case State::Abandoned:
        *out = mHomingAimDir;
        return;
    }

    // Any other state keeps the last aim direction as well.
    *out = mHomingAimDir;
}

bool ArrowShootHoming::isTargetRidingPlayerMoving() const {
    auto* bullet = sead::DynamicCast<uking::act::Bullet>(getActor());
    if (!bullet)
        return false;

    if (!bullet->mOwnerLink.hasProc())
        return false;

    if (!ksys::act::isPlayerProfile(&bullet->mOwnerLink))
        return false;

    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(&bullet->mOwnerLink, &access);

    bool result = false;
    if (ksys::act::isRidingActor(&access)) {
        sead::Vector3f velocity = ksys::act::acc::getVelocity(access);
        result = velocity.length() >= 0.1f;
    }

    return result;
}

}  // namespace uking::action
