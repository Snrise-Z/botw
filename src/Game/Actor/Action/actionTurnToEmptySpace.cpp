#include "Game/Actor/Action/actionTurnToEmptySpace.h"

#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

TurnToEmptySpace::TurnToEmptySpace(const InitArg& arg) : TurnAndLookToObjNotAnimDriven(arg) {}

TurnToEmptySpace::~TurnToEmptySpace() = default;

bool TurnToEmptySpace::init_(sead::Heap* heap) {
    return TurnAndLookToObjNotAnimDriven::init_(heap);
}

void TurnToEmptySpace::enter_(ksys::act::ai::InlineParamPack* params) {
    findEmptyDirection();
    TurnAndLookToObjNotAnimDriven::enter_(params);
}

void TurnToEmptySpace::leave_() {
    TurnAndLookToObjNotAnimDriven::leave_();
}

void TurnToEmptySpace::loadParams_() {
    TurnAndLookToObjNotAnimDriven::loadParams_();
    getStaticParam(&mCheckDistance_s, "CheckDistance");
    getStaticParam(&mCheckAngOffset_s, "CheckAngOffset");
    getStaticParam(&mCheckShapeRadius_s, "CheckShapeRadius");
    getStaticParam(&mCastOffset_s, "CastOffset");
    getStaticParam(&mCheckAngOffsetX_s, "CheckAngOffsetX");
}

void TurnToEmptySpace::calc_() {
    TurnAndLookToObjNotAnimDriven::calc_();
}

sead::Vector3f* TurnToEmptySpace::getTurnTargetPos() {
    return &mTurnTargetPos;
}

// NON_MATCHING: register allocation and instruction scheduling only. The original keeps the base
// direction and the rotation matrix in different callee-saved registers and orders the inlined
// quaternion/matrix arithmetic differently; the loop count and computed directions match.
void TurnToEmptySpace::findEmptyDirection() {
    mTurnTargetPos = *mTurnPosition_d;

    ksys::phys::SphereCast cast(
        ksys::phys::ContactLayer::EntityNPC_NoHitPlayer, ksys::phys::GroundHit::HitAll, nullptr,
        0x80, ksys::phys::ShapeCast::Mode::StopAtFirstHit, sead::Vector3f::zero,
        *mCheckShapeRadius_s, sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);

    auto* contact_point_info = cast.getContactPointInfo();
    contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityObject);
    contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityGround);
    contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);

    const sead::Matrix34f& mtx = getActor()->getMtx();

    // The cast starts at the actor's position, raised by the sphere radius plus a small margin.
    sead::Vector3f from(mtx.m[0][3], mtx.m[1][3] + *mCheckShapeRadius_s + 1.0f, mtx.m[2][3]);

    // Search horizontally in the direction the actor is facing.
    sead::Vector3f dir(mtx.m[0][2], 0.0f, mtx.m[2][2]);
    dir.normalize();

    // The un-pitched facing direction is used for the position the actor turns towards.
    const sead::Vector3f forward = dir;

    // The perpendicular axis used to pitch the search direction up or down.
    sead::Vector3f side = sead::Vector3f::ey.cross(dir);
    side.normalize();

    sead::Quatf quat;
    sead::Matrix33f rot;

    quat.setAxisRadian(sead::Vector3f::ey, *mCheckAngOffset_s);
    rot.fromQuat(quat);
    dir.rotate(rot);

    quat.setAxisRadian(side, *mCheckAngOffsetX_s);
    rot.fromQuat(quat);
    dir.rotate(rot);

    // The pitched direction the swings below are measured from.
    const sead::Vector3f base_dir = dir;

    const f32 cast_offset = *mCastOffset_s;
    const f32 check_distance = *mCheckDistance_s;
    const f32 displacement = cast_offset + check_distance;

    // Try the initial direction first, then swing to the left and right in growing steps.
    sead::Vector3f out_dir = forward;
    f32 angle = 10.0f;
    f32 sign = 1.0f;
    for (int i = 0; i < 11; ++i) {
        const sead::Vector3f start = from - dir * cast_offset;
        cast.setStartAndDisplacementScaled(start, dir, displacement);

        if (!cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
            // Nothing straight ahead; make sure the way back to the actor is clear as well.
            const sead::Vector3f end = start + dir * displacement;
            cast.setStartAndEnd(end, from);
            if (!cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
                mTurnTargetPos = from + out_dir * check_distance;
                return;
            }
        }

        angle = (sign >= 0.0f ? -0.0f : 20.0f) - angle;
        sign = -sign;

        quat.setAxisAngle(sead::Vector3f::ey, angle);
        rot.fromQuat(quat);
        dir = base_dir;
        dir.rotate(rot);
        out_dir = forward;
        out_dir.rotate(rot);
    }
}

}  // namespace uking::action
