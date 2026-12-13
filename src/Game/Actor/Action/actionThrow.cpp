#include "Game/Actor/Action/actionThrow.h"

namespace uking::action {

Throw::Throw(const InitArg& arg) : StopBase(arg), mController(this) {}

Throw::~Throw() = default;

bool Throw::init_(sead::Heap* heap) {
    ASController& controller = mController;
    return controller.init(heap);
}

void Throw::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);
    playThrowAS();
    mFlags.reset(Flag::Changeable);
    mController.resetFlags();
    ASController& controller = mController;
    controller.enter(params);
}

void Throw::leave_() {
    StopBase::leave_();
}

void Throw::loadParams_() {
    StopBase::loadParams_();
    ASController& controller = mController;
    controller.loadParams();
}

void Throw::calc_() {
    StopBase::calc_();
    ASController& controller = mController;
    controller.calc();
    if (isFinishedAS(0, 0))
        setFinished();
}

void Throw::playThrowAS() {
    playAS("Throw", false, 0, 0, -1.0f);
}

}  // namespace uking::action
