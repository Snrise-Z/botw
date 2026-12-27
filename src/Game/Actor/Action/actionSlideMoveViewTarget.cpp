#include "Game/Actor/Action/actionSlideMoveViewTarget.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

SlideMoveViewTarget::SlideMoveViewTarget(const InitArg& arg) : MoveBase(arg) {}

SlideMoveViewTarget::~SlideMoveViewTarget() = default;

bool SlideMoveViewTarget::init_(sead::Heap* heap) {
    return MoveBase::init_(heap);
}

void SlideMoveViewTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    updateASTurnAngleToTarget();
    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
    MoveBase::enter_(params);
}

void SlideMoveViewTarget::updateASTurnAngleToTarget() {
    sead::Vector3f dir;
    getMoveDir(&dir);
    dir.y = 0.0f;
    dir.normalize();
    sead::Vector3f front;
    getActor()->getMtx().getBase(front, 2);
    front.y = 0.0f;
    front.normalize();

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front, dir, sead::Vector3f::ey);
    if (auto* as = getActor()->getASList())
        as->setObjectValue(9, 0, sead::Mathf::rad2deg(angle) * axis.y);
}

void SlideMoveViewTarget::leave_() {
    MoveBase::leave_();
}

void SlideMoveViewTarget::loadParams_() {
    MoveBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void SlideMoveViewTarget::calc_() {
    updateASTurnAngleToTarget();
    MoveBase::calc_();
}

void SlideMoveViewTarget::getMoveDir(sead::Vector3f* out) {
    out->setSub(*mTargetPos_d, getActor()->getMtx().getTranslation());
    out->normalize();
}

void SlideMoveViewTarget::rotateToMoveDir(ksys::phys::CharacterController* controller,
                                          const sead::Vector3f&) {
    const auto* target = ai::getEnemyTargetPos(getActor());
    const auto pos = getActor()->getMtx().getTranslation();
    auto dir = *target;
    dir -= pos;
    dir.y = 0.0f;
    dir.normalize();
    MoveBase::rotateToMoveDir(controller, dir);
}

}  // namespace uking::action
