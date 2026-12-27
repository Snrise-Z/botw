#include "Game/Actor/Action/actionForkIgniteCarriedActor.h"

namespace uking::action {

ForkIgniteCarriedActor::ForkIgniteCarriedActor(const InitArg& arg) : Fork(arg), mController(this) {}

ForkIgniteCarriedActor::~ForkIgniteCarriedActor() = default;

bool ForkIgniteCarriedActor::init_(sead::Heap* heap) {
    if (!Fork::init_(heap))
        return false;

    ASController& controller = mController;
    return controller.init(heap);
}

void ForkIgniteCarriedActor::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);
    mController.resetFlags();
    ASController& controller = mController;
    controller.enter(params);
}

void ForkIgniteCarriedActor::leave_() {
    ASController& controller = mController;
    controller.leave();
    Fork::leave_();
}

void ForkIgniteCarriedActor::loadParams_() {
    Fork::loadParams_();
    ASController& controller = mController;
    controller.loadParams();
}

void ForkIgniteCarriedActor::calc_() {
    Fork::calc_();
}

}  // namespace uking::action
