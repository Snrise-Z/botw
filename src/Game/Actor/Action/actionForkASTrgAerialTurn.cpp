#include "Game/Actor/Action/actionForkASTrgAerialTurn.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

ForkASTrgAerialTurn::ForkASTrgAerialTurn(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkASTrgAerialTurn::~ForkASTrgAerialTurn() = default;

bool ForkASTrgAerialTurn::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkASTrgAerialTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ForkASTrgAerialTurn::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkASTrgAerialTurn::loadParams_() {
    getStaticParam(&mPosStayRatio_s, "PosStayRatio");
    getStaticParam(&mRotStayRatio_s, "RotStayRatio");
    getStaticParam(&mAngSpd_s, "AngSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsOnASEventChangeable_s, "IsOnASEventChangeable");
    getStaticParam(&mIsUpdateRotSpd_s, "IsUpdateRotSpd");
}

void ForkASTrgAerialTurn::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: the negated gravity is spilled before normalization, while the target coordinates
// are subtracted in registers instead of copying the target to the stack first.
void ForkASTrgAerialTurn::calcTurnAxisAndAngle(sead::Vector3f* axis, f32* angle) {
    auto* actor = mActor;
    const auto pos = actor->getMtx().getTranslation();
    sead::Vector3f up;
    act::getActorGravity(&up, actor);
    up.negate();
    if (up.normalize() < sead::Mathf::epsilon())
        up.set(sead::Vector3f::ey);

    auto dir = *mTargetPos_d - pos;
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    sead::Vector3f front;
    actor->getMtx().getBase(front, 2);
    ksys::util::projectOnPlane(&front, front, up);
    front.normalize();
    ksys::util::calcRotationAxisAndAngle(axis, angle, front, dir, sead::Vector3f::ey);
}

}  // namespace uking::action
