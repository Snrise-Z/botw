#include "Game/Actor/Action/actionForkForceIgniteCarriedActor.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkForceIgniteCarriedActor::ForkForceIgniteCarriedActor(const InitArg& arg)
    : Fork(arg), mController(this) {}

ForkForceIgniteCarriedActor::~ForkForceIgniteCarriedActor() = default;

bool ForkForceIgniteCarriedActor::init_(sead::Heap* heap) {
    if (!Fork::init_(heap))
        return false;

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

    switch (mController.mState) {
    case ConnectIgniteActorASController::State::Ready:
        setEndState();
        break;
    case ConnectIgniteActorASController::State::Failed:
        setFailed();
        break;
    default:
        Fork::calc_();
        ASController& controller = mController;
        controller.calc();
        connectCalcChildWhenProcReady(&mController);
        break;
    }
}

}  // namespace uking::action
