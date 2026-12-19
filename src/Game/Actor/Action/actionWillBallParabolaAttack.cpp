#include "Game/Actor/Action/actionWillBallParabolaAttack.h"

#include <math/seadBoundBox.h>
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

WillBallParabolaAttack::WillBallParabolaAttack(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WillBallParabolaAttack::~WillBallParabolaAttack() = default;

bool WillBallParabolaAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the direction components, the min() result and the random scale are kept in a
// different set of registers and the vector stores are merged into pairs, so a couple of
// instructions are scheduled differently; every value and branch is identical.
void WillBallParabolaAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f target_pos = *mTargetPos_d;

    sead::Vector3f dir = target_pos - actor_pos;
    f32 dist = dir.length();
    if (dist > 0.0f)
        dir *= 1.0f / dist;

    if (dist < *mMinMoveXZ_s) {
        dir *= *mMinMoveXZ_s;
        target_pos = actor_pos + dir;
        dist = dir.length();
        if (dist > 0.0f)
            dir *= 1.0f / dist;
    }

    if (auto* body = mActor->getMainBody()) {
        mOldGravityFactor = body->getGravityFactor();
        body->setGravityFactor(*mGravityScale_s);

        sead::BoundBox3f aabb;
        body->getAabbInLocal(&aabb);
        target_pos.y += aabb.getSizeY() * 0.5f + 1.0f;
    }

    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, mActor);
    gravity *= 0.0011111111f;

    f32 jump_speed;
    f32 jump_time;
    if (!uking::act::calcJumpSpeedAndTimeForHeight(*mMaxHeight_s, &jump_speed, &jump_time,
                                                   &actor_pos, &target_pos, &gravity))
        jump_speed = *mMaxSpeed_s;

    dir.normalize();
    const f32 speed = sead::Mathf::min(jump_speed, *mMaxSpeed_s);
    const f32 vertical_speed = uking::act::calcJumpSpeedForHeightMaybe(*mMaxHeight_s, &gravity);

    const f32 scale = sead::GlobalRandom::instance()->getF32Range(0.95f, 1.0f);
    sead::Vector3f velocity;
    velocity.x = dir.x * speed * scale;
    velocity.y = vertical_speed * scale;
    velocity.z = dir.z * speed * scale;
    static_cast<ksys::act::WeaponBase*>(mActor)->setVelocity(velocity);

    mIsFalling = false;
}

void WillBallParabolaAttack::leave_() {
    if (auto* body = getActor()->getMainBody())
        body->setGravityFactor(mOldGravityFactor);
}

void WillBallParabolaAttack::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mMaxHeight_s, "MaxHeight");
    getStaticParam(&mMinMoveXZ_s, "MinMoveXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mGravityScale_s, "GravityScale");
}

void WillBallParabolaAttack::calc_() {
    auto* actor = getActor();
    if (actor->getVelocity().y < 0.0f)
        mIsFalling = true;

    if (mIsFalling && uking::act::isBgGroundHit(actor, false))
        setFinished();
}

}  // namespace uking::action
