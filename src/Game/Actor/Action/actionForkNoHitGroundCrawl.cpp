#include "Game/Actor/Action/actionForkNoHitGroundCrawl.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

ForkNoHitGroundCrawl::ForkNoHitGroundCrawl(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkNoHitGroundCrawl::~ForkNoHitGroundCrawl() = default;

bool ForkNoHitGroundCrawl::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkNoHitGroundCrawl::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::Vector3f& velocity = getActor()->getVelocity();
    const f32 speed = sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z);

    mSpeed.value = speed;
    mSpeed.prev_value = speed;

    mFlags.set(Flag::Changeable);
}

void ForkNoHitGroundCrawl::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkNoHitGroundCrawl::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mEndRadius_s, "EndRadius");
}

// NON_MATCHING: register and stack allocation differ from the original (it keeps the movement
// position in stack slots and selects the smaller speed with a branch, while ours keeps it in
// registers and selects it branchlessly); the arithmetic, the ray casts, the rigid body update and
// the end distance check are identical.
void ForkNoHitGroundCrawl::calc_() {
    mSpeed += 0.2f;

    ksys::act::Actor* actor = getActor();
    sead::Vector3f pos = actor->getMtx().getTranslation();

    sead::Vector3f dir = *mTargetPos_d - pos;
    const f32 dist = dir.length();
    if (dist > 0.0f)
        dir *= 1.0f / dist;

    mSpeed.setToMin(dist < *mMaxSpeed_s ? dist : *mMaxSpeed_s);
    mSpeed.updateStats();

    const f32 speed = sead::Mathf::min(dist, mSpeed.mean);
    const f32 move_y = pos.y + dir.y * speed + 1.0f;
    pos.x += dir.x * speed;
    pos.z += dir.z * speed;

    pos.y = mTargetPos_d->y + 1.0f;
    if (!uking::act::raycastBgAlongDirMaybe(10.0f, &pos, pos, -sead::Vector3f::ey)) {
        pos.y = move_y;
        if (!uking::act::raycastBgAlongDirMaybe(10.0f, &pos, pos, -sead::Vector3f::ey))
            pos.y -= 10.0f;
    }

    sead::Matrix34f mtx = actor->getMtx();
    mtx.setTranslation(pos);
    if (auto* body = actor->getMainBody())
        body->changePositionAndRotation(mtx, sead::Mathf::epsilon());

    const f32 dx = pos.x - mTargetPos_d->x;
    const f32 dz = pos.z - mTargetPos_d->z;
    if (sead::Mathf::sqrt(dx * dx + dz * dz) < *mEndRadius_s)
        setFinished();
}

}  // namespace uking::action
