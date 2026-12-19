#include "Game/Actor/Action/actionWaterSurfaceMove.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

namespace {

/// Returns the distance from @a from to @a to.
f32 getDistanceTo(const sead::Vector3f& from, const sead::Vector3f& to) {
    const f32 dx = to.x - from.x;
    const f32 dy = to.y - from.y;
    const f32 dz = to.z - from.z;
    return sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);
}

}  // namespace

WaterSurfaceMove::WaterSurfaceMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaterSurfaceMove::~WaterSurfaceMove() = default;

bool WaterSurfaceMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaterSurfaceMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mSpeed.value = *mSpeed_d / 30.0f;
    mSpeed.prev_value = mSpeed.value;
}

void WaterSurfaceMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaterSurfaceMove::loadParams_() {
    getDynamicParam(&mSpeed_d, "Speed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the compiler schedules the load of the target's z component before the x and y
// subtractions and keeps the three difference components in a different permutation of the float
// registers. All values, calls and branches are identical.
void WaterSurfaceMove::calc_() {
    const sead::Vector3f pos = mActor->getMtx().getTranslation();

    mSpeed.updateStats();

    sead::Matrix34f home_mtx;
    mActor->getHomeMtx(&home_mtx);

    auto* body = mActor->getMainBody();

    if (getDistanceTo(pos, *mTargetPos_d) <= mSpeed.mean) {
        home_mtx.setTranslation(*mTargetPos_d);
        if (body) {
            body->setTransform(home_mtx, ksys::phys::PropagateToLinkedMotions{true});
            body->setLinearVelocity(sead::Vector3f::zero);
        }
        setFinished();
        return;
    }

    const sead::Vector3f& target = *mTargetPos_d;
    const f32 step = mSpeed.mean * ksys::VFR::instance()->getDeltaFrame();

    const f32 dx = target.x - pos.x;
    const f32 dy = target.y - pos.y;
    const f32 dz = target.z - pos.z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);

    sead::Vector3f new_pos;
    if (dist <= step) {
        new_pos = target;
    } else {
        const f32 inv = 1.0f / dist;
        new_pos.x = pos.x + step * (dx * inv);
        new_pos.y = pos.y + step * (dy * inv);
        new_pos.z = pos.z + step * (dz * inv);
    }

    home_mtx.setTranslation(new_pos);
    if (body)
        body->changePositionAndRotation(home_mtx);
}

}  // namespace uking::action
