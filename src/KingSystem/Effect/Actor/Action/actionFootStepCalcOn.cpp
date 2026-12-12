#include "KingSystem/Effect/Actor/Action/actionFootStepCalcOn.h"

namespace ksys::eft {

FootStepCalcOn::FootStepCalcOn(const InitArg& arg) : ksys::act::ai::Action(arg) {}

FootStepCalcOn::~FootStepCalcOn() = default;

bool FootStepCalcOn::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void FootStepCalcOn::enter_(ksys::act::ai::InlineParamPack* params) {
    setCalcOn(true);
}

void FootStepCalcOn::leave_() {
    setCalcOn(false);
}

void FootStepCalcOn::loadParams_() {
    getDynamicParam(&mActor_d, "Actor");
    getDynamicParam(&mInstanceName_d, "InstanceName");
}

void FootStepCalcOn::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace ksys::eft
