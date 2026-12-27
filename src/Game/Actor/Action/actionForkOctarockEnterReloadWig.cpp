#include "Game/Actor/Action/actionForkOctarockEnterReloadWig.h"

namespace uking::action {

ForkOctarockEnterReloadWig::ForkOctarockEnterReloadWig(const InitArg& arg)
    : Fork(arg), mController(this) {}

ForkOctarockEnterReloadWig::~ForkOctarockEnterReloadWig() = default;

bool ForkOctarockEnterReloadWig::init_(sead::Heap* heap) {
    if (!Fork::init_(heap))
        return false;
    ASController& controller = mController;
    return controller.init(heap);
}

void ForkOctarockEnterReloadWig::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);
    mIsHideStateUpdated = false;
    mController.resetFlags();
    ASController& controller = mController;
    controller.enter(params);
}

void ForkOctarockEnterReloadWig::leave_() {
    Fork::leave_();
}

void ForkOctarockEnterReloadWig::loadParams_() {
    Fork::loadParams_();
    ASController& controller = mController;
    controller.loadParams();
    mController.mActorPartsName = "Wig";
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

void ForkOctarockEnterReloadWig::calc_() {
    Fork::calc_();
}

}  // namespace uking::action
