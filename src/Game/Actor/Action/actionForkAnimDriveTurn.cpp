#include "Game/Actor/Action/actionForkAnimDriveTurn.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

ForkAnimDriveTurn::ForkAnimDriveTurn(const InitArg& arg) : ForkAnimDriveMove(arg) {}

ForkAnimDriveTurn::~ForkAnimDriveTurn() = default;

bool ForkAnimDriveTurn::init_(sead::Heap* heap) {
    return ForkAnimDriveMove::init_(heap);
}

void ForkAnimDriveTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkAnimDriveMove::enter_(params);

    sead::Vector3f dir = *mTargetPos_d;
    dir -= mActor->getMtx().getTranslation();
    dir.normalize();

    sead::Vector3f base;
    mActor->getMtx().getBase(base, 2);

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, base, dir, sead::Vector3f::ey);

    // AS object 9 receives the vertical component of the turn axis scaled by the turn angle,
    // in degrees.
    mActor->getASList()->setObjectValue(9, 0, sead::Mathf::rad2deg(axis.y * angle));
}

void ForkAnimDriveTurn::leave_() {
    ForkAnimDriveMove::leave_();
}

void ForkAnimDriveTurn::loadParams_() {
    ForkAnimDriveMove::loadParams_();
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ForkAnimDriveTurn::calc_() {
    ForkAnimDriveMove::calc_();
}

}  // namespace uking::action
