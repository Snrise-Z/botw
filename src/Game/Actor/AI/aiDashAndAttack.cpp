#include "Game/Actor/AI/aiDashAndAttack.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/seadGeometry.h"
#include "KingSystem/Utils/seadSegment.h"

namespace uking::ai {

DashAndAttack::DashAndAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DashAndAttack::~DashAndAttack() = default;

bool DashAndAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: codegen only. The compiler addresses the local target position and inline param
// pack through the frame pointer instead of the stack pointer, and schedules the base-link
// initialisation and vector arithmetic differently. The calls, their arguments and the child
// changes are identical.
void DashAndAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f target_pos;
    isDashPathClear(&target_pos);

    if (*mIsAbleSkipNear_s && willReachTargetWithinAttackRange()) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(target_pos, "TargetPos", -1);
        changeChild("斬り付け", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(target_pos, "TargetPos", -1);
        changeChild("駆け寄り", &pack);
    }
}

void DashAndAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: codegen only. The compiler lays the local inline param pack and target position
// out in the opposite order within the frame and addresses them through the frame pointer instead
// of the stack pointer, keeps some position components in different registers and uses a different
// floating-point branch predicate for the TiredAngle comparison. The control flow, calls and
// computed values are identical.
void DashAndAttack::calc_() {
    sead::Vector3f target_pos;
    isDashPathClear(&target_pos);

    auto* child = getCurrentChild();
    child->setDynamicParam(target_pos, "TargetPos");

    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("駆け寄り")) {
            setFinished();
        } else if (willReachTargetWithinAttackRange()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("斬り付け", &pack);
        } else {
            setFailed();
        }
        return;
    }

    if (!child->isChangeable())
        return;

    if (willReachTargetWithinAttackRange()) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(target_pos, "TargetPos", -1);
        changeChild("斬り付け", &pack);
        return;
    }

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f dir = actor_pos - *mTargetPos_d;
    dir.negate();
    dir.normalize();

    if (mActor->getMtx().getBase(2).dot(dir) < sead::Mathf::cos(*mTiredAngle_s)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(target_pos, "TargetPos", -1);
        changeChild("斬り付け", &pack);
    }
}

// NON_MATCHING: codegen only. The sideways direction is built as a cross product with the up
// vector, which this compiler expands into individual component multiplies (including a load of
// the up vector) instead of the original's explicit component swap, and it keeps the direction and
// offset components in registers instead of spilling them. The computed vector, call arguments and
// stored result are identical.
void DashAndAttack::isDashPathClear(sead::Vector3f* out) {
    ksys::act::Actor* actor = mActor;
    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();

    sead::Vector3f dir;
    dir.set(mTargetPos_d->x - actor_pos.x, 0.0f, mTargetPos_d->z - actor_pos.z);
    dir.normalize();

    sead::Vector3f offset = dir.cross(sead::Vector3f::ey);
    offset.multScalar(*mOffsetLR_s);

    sead::Vector3f dash_pos;
    dash_pos.setAdd(*mTargetPos_d, offset);

    if (uking::act::checkNavMeshLineOfSightFromPosToPos(-1.0f, -1.0f, actor, *mTargetPos_d,
                                                        dash_pos, out, -1)) {
        *out = dash_pos;
    }
}

// NON_MATCHING: codegen only. The compiler keeps the actor/target positions and velocities in
// different registers and spills one velocity component to the stack, enlarging the frame. The two
// segments, the velocity clamp and the distance comparison are identical.
bool DashAndAttack::willReachTargetWithinAttackRange() {
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

    sead::Vector3f actor_vel = mActor->getVelocity();
    actor_vel.y = 0.0f;

    sead::Vector3f target_pos = *mTargetPos_d;
    target_pos.y = actor_pos.y;

    sead::Vector3f target_vel = *mTargetVel_d;
    target_vel.y = 0.0f;

    const f32 target_speed = target_vel.length();
    if (target_speed > *mTargetSpeedClampMax_s && *mTargetSpeedClampMax_s > 0.0f)
        target_vel *= *mTargetSpeedClampMax_s / target_speed;

    const f32 frame = static_cast<f32>(*mAttackFrame_s);
    const sead::Vector3f actor_end = actor_pos + actor_vel * frame;
    const sead::Vector3f target_end = target_pos + target_vel * frame;

    const sead::Segment<sead::Vector3f> actor_seg(actor_pos, actor_end);
    const sead::Segment<sead::Vector3f> target_seg(target_pos, target_end);

    const f32 range = *mAttackRange_s + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
    return sead::Geometry::calcSquaredDistanceSegmentToSegment(actor_seg, target_seg, nullptr,
                                                               nullptr) <= range * range;
}

void DashAndAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackFrame_s, "AttackFrame");
    getStaticParam(&mOffsetLR_s, "OffsetLR");
    getStaticParam(&mAttackRange_s, "AttackRange");
    getStaticParam(&mTiredAngle_s, "TiredAngle");
    getStaticParam(&mTargetSpeedClampMax_s, "TargetSpeedClampMax");
    getStaticParam(&mIsAbleSkipNear_s, "IsAbleSkipNear");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
}

}  // namespace uking::ai
