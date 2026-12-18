#include "Game/Actor/Action/actionViewLevelFlyMove.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

ViewLevelFlyMove::ViewLevelFlyMove(const InitArg& arg) : WizzrobeVisibleWalk(arg) {}

ViewLevelFlyMove::~ViewLevelFlyMove() = default;

bool ViewLevelFlyMove::init_(sead::Heap* heap) {
    return WizzrobeVisibleWalk::init_(heap);
}

void ViewLevelFlyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    WizzrobeVisibleWalk::enter_(params);
}

void ViewLevelFlyMove::leave_() {
    WizzrobeVisibleWalk::leave_();
}

void ViewLevelFlyMove::loadParams_() {
    WizzrobeVisibleWalk::loadParams_();
    getDynamicParam(&mAttPos_d, "AttPos");
}

void ViewLevelFlyMove::calc_() {
    WizzrobeVisibleWalk::calc_();
}

// NON_MATCHING: the compiler loads the actor position before the attachment position for each
// component instead of after it and assigns the two differences to different registers; the
// arithmetic and the stores are identical.
void ViewLevelFlyMove::getLookDir(sead::Vector3f* dir) {
    const sead::Vector3f& att_pos = *mAttPos_d;
    const sead::Matrix34f& mtx = mActor->getMtx();

    const f32 x = att_pos.x - mtx.m[0][3];
    const f32 z = att_pos.z - mtx.m[2][3];
    dir->x = x;
    dir->y = 0.0f;
    dir->z = z;
}

// NON_MATCHING: codegen only. The compiler interleaves the loads for the two delta components
// differently, writes the zero Y component of delta earlier, and copies the resulting direction
// component-wise through two extra pointer registers (costing one more callee-saved register)
// instead of a wide store followed by a narrow one; the computed values and branches are
// identical.
void ViewLevelFlyMove::updateFrontDir(sead::Vector3f* dir) {
    sead::Vector3f target_pos;
    getTargetPos(&target_pos);

    const sead::Matrix34f& mtx = mActor->getMtx();
    sead::Vector3f delta(target_pos.x - mtx.m[0][3], 0.0f, target_pos.z - mtx.m[2][3]);
    sead::Vector3f vel = mActor->getVelocity();
    vel.y = 0.0f;

    if (delta.x == 0.0f && delta.z == 0.0f) {
        if (vel.x == 0.0f && vel.z == 0.0f)
            return;
    } else {
        delta.normalize();

        if (vel.x == 0.0f && vel.z == 0.0f) {
            *dir = delta;
            return;
        }

        vel.normalize();
        const f32 max_angle = ksys::VFR::instance()->getDeltaFrame() * sead::Mathf::deg2rad(4.0f);
        ksys::util::rotateDirTowards(&vel, vel, delta, max_angle);
    }

    vel.normalize();
    *dir = vel;
}

}  // namespace uking::action
