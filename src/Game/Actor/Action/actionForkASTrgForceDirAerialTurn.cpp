#include "Game/Actor/Action/actionForkASTrgForceDirAerialTurn.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

ForkASTrgForceDirAerialTurn::ForkASTrgForceDirAerialTurn(const InitArg& arg)
    : ForkASTrgAerialTurn(arg) {}

ForkASTrgForceDirAerialTurn::~ForkASTrgForceDirAerialTurn() = default;

bool ForkASTrgForceDirAerialTurn::init_(sead::Heap* heap) {
    return ForkASTrgAerialTurn::init_(heap);
}

void ForkASTrgForceDirAerialTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkASTrgAerialTurn::enter_(params);
}

void ForkASTrgForceDirAerialTurn::leave_() {
    ForkASTrgAerialTurn::leave_();
}

void ForkASTrgForceDirAerialTurn::loadParams_() {
    ForkASTrgAerialTurn::loadParams_();
    getStaticParam(&mDir_s, "Dir");
}

void ForkASTrgForceDirAerialTurn::calc_() {
    ForkASTrgAerialTurn::calc_();
}

// NON_MATCHING: the gravity vector is negated and spilled to the stack instead of staying in
// registers (the same codegen difference as getActorFrontOnGravityPlane in actionAirOctaMoveBase)
// and the actor pointer is reloaded after the plane projections; the values, calls and branches are
// identical.
void ForkASTrgForceDirAerialTurn::calcTurnAxisAndAngle(sead::Vector3f* axis, f32* angle) {
    sead::Vector3f up_dir;
    uking::act::getActorGravity(&up_dir, mActor);
    up_dir = -up_dir;
    if (up_dir.normalize() < sead::Mathf::epsilon())
        up_dir = sead::Vector3f::ey;

    sead::Vector3f target_dir = *mTargetPos_d - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&target_dir, target_dir, up_dir);
    target_dir.normalize();

    sead::Vector3f front_dir = mActor->getMtx().getBase(2);
    ksys::util::projectOnPlane(&front_dir, front_dir, up_dir);
    front_dir.normalize();

    ksys::util::calcRotationAxisAndAngle(axis, angle, front_dir, target_dir, sead::Vector3f::ey);

    if (axis->y * *angle * *mDir_s < 0.0f) {
        *angle = sead::Mathf::abs(sead::Mathf::pi2() - sead::Mathf::abs(*angle));
        axis->y = *mDir_s * sead::Mathf::abs(axis->y);
    }
}

}  // namespace uking::action
