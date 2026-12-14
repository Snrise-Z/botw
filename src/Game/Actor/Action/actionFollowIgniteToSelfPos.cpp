#include "Game/Actor/Action/actionFollowIgniteToSelfPos.h"

namespace uking::action {

FollowIgniteToSelfPos::FollowIgniteToSelfPos(const InitArg& arg)
    : ASPlayRotateTurnToTarget(arg), mController(this) {}

FollowIgniteToSelfPos::~FollowIgniteToSelfPos() = default;

bool FollowIgniteToSelfPos::init_(sead::Heap* heap) {
    if (!ASPlayRotateTurnToTarget::init_(heap))
        return false;

    ASController& controller = mController;
    return controller.init(heap);
}

void FollowIgniteToSelfPos::enter_(ksys::act::ai::InlineParamPack* params) {
    ASPlayRotateTurnToTarget::enter_(params);
    mController.resetFlags();
    ASController& controller = mController;
    controller.enter(params);
}

void FollowIgniteToSelfPos::leave_() {
    ASPlayRotateTurnToTarget::leave_();
    ASController& controller = mController;
    controller.leave();
}

void FollowIgniteToSelfPos::loadParams_() {
    ASPlayRotateTurnToTarget::loadParams_();
    ASController& controller = mController;
    controller.loadParams();
}

void FollowIgniteToSelfPos::calc_() {
    ASPlayRotateTurnToTarget::calc_();
    ASController& controller = mController;
    controller.calc();
}

bool FollowIgniteToSelfPos::handleMessage_(const ksys::Message& message) {
    ASController& controller = mController;
    return controller.handleMessage(message);
}

}  // namespace uking::action
