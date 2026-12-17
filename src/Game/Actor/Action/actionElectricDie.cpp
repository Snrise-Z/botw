#include "Game/Actor/Action/actionElectricDie.h"

#include "Game/Actor/actActorUtil.h"

namespace uking::action {

ElectricDie::ElectricDie(const InitArg& arg) : ElectricBlownOff(arg) {}

ElectricDie::~ElectricDie() = default;

void ElectricDie::enter_(ksys::act::ai::InlineParamPack* params) {
    ElectricBlownOff::enter_(params);
    uking::act::disableAttClientsAndTgtBodyContact(mActor);
}

void ElectricDie::leave_() {
    uking::act::restoreTgtBodyContactLayer(mActor);
    ElectricBlownOff::leave_();
}

void ElectricDie::loadParams_() {
    ElectricBlownOff::loadParams_();
}

}  // namespace uking::action
