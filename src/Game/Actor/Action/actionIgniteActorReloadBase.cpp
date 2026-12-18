#include "Game/Actor/Action/actionIgniteActorReloadBase.h"

namespace uking::action {

IgniteActorReloadBase::IgniteActorReloadBase(const InitArg& arg)
    : OnetimeStopASPlay(arg), mController(this) {}

IgniteActorReloadBase::~IgniteActorReloadBase() = default;

bool IgniteActorReloadBase::init_(sead::Heap* heap) {
    ASController& controller = mController;
    return controller.init(heap);
}

void IgniteActorReloadBase::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopASPlay::enter_(params);
    mController.resetFlags();
    ASController& controller = mController;
    controller.enter(params);
}

void IgniteActorReloadBase::leave_() {
    ASController& controller = mController;
    controller.leave();
    OnetimeStopASPlay::leave_();
}

void IgniteActorReloadBase::loadParams_() {
    OnetimeStopASPlay::loadParams_();
    ASController& controller = mController;
    controller.loadParams();
}

void IgniteActorReloadBase::calc_() {
    OnetimeStopASPlay::calc_();
    if (isFinished() || isFailed())
        return;

    ASController& controller = mController;
    controller.calc();
}

}  // namespace uking::action
