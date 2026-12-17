#include "Game/Actor/Action/actionForkForceIgniteCarriedActor.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkForceIgniteCarriedActor::ForkForceIgniteCarriedActor(const InitArg& arg)
    : Fork(arg), mController(this) {}

ForkForceIgniteCarriedActor::~ForkForceIgniteCarriedActor() = default;

bool ForkForceIgniteCarriedActor::init_(sead::Heap* heap) {
    if (!Fork::init_(heap))
        return false;

    // Binding the controller through its base class keeps the call virtual, as in the original;
    // the controller's overrides have not been decompiled yet.
    ASController& controller = mController;
    return controller.init(heap);
}

void ForkForceIgniteCarriedActor::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);
    mController.resetFlags();
    ASController& controller = mController;
    controller.enter(params);
}

void ForkForceIgniteCarriedActor::leave_() {
    ASController& controller = mController;
    controller.leave();
    Fork::leave_();
}

void ForkForceIgniteCarriedActor::loadParams_() {
    Fork::loadParams_();
    ASController& controller = mController;
    controller.loadParams();
    getStaticParam(&mIsCheckAfterChildState_s, "IsCheckAfterChildState");
}

void ForkForceIgniteCarriedActor::calc_() {
    if (isFinished() || isFailed()) {
        if (*mIsCheckAfterChildState_s && !getActor()->getConnectedCalcChild())
            setFailed();
        return;
    }

    const auto state = mController.mState;
    if (state == ConnectIgniteActorASController::State::Ready) {
        setEndState();
        return;
    }
    if (state == ConnectIgniteActorASController::State::Failed) {
        setFailed();
        return;
    }

    Fork::calc_();
    ASController& controller = mController;
    controller.calc();
    connectCalcChildWhenProcReady(&mController);
}

}  // namespace uking::action
