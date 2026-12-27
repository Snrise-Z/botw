#include "Game/Actor/AI/aiGuardianBezierRailMove.h"

#include "Game/Actor/actGuardian.h"

namespace uking::ai {

GuardianBezierRailMove::GuardianBezierRailMove(const InitArg& arg) : RailMoveWithClose(arg) {}

GuardianBezierRailMove::~GuardianBezierRailMove() = default;

bool GuardianBezierRailMove::init_(sead::Heap* heap) {
    return RailMoveWithClose::init_(heap);
}

void GuardianBezierRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    RailMoveWithClose::enter_(params);
    if (auto* guardian = sead::DynamicCast<act::Guardian>(mActor))
        guardian->mControllerFlags.set(act::Guardian::ControllerFlag::BezierRailMove);
}

void GuardianBezierRailMove::calc_() {
    RailMoveWithClose::calc_();
}

void GuardianBezierRailMove::leave_() {
    RailMoveWithClose::leave_();
    if (auto* guardian = sead::DynamicCast<act::Guardian>(mActor))
        guardian->mControllerFlags.reset(act::Guardian::ControllerFlag::BezierRailMove);
}

void GuardianBezierRailMove::loadParams_() {
    RailMoveWithClose::loadParams_();
}

}  // namespace uking::ai
