#include "Game/Actor/Action/actionWaitForStaminaUpDemoEnd.h"

#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::action {

WaitForStaminaUpDemoEnd::WaitForStaminaUpDemoEnd(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaitForStaminaUpDemoEnd::~WaitForStaminaUpDemoEnd() = default;

bool WaitForStaminaUpDemoEnd::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaitForStaminaUpDemoEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void WaitForStaminaUpDemoEnd::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaitForStaminaUpDemoEnd::loadParams_() {}

void WaitForStaminaUpDemoEnd::calc_() {
    if (isFinished())
        return;
    if (isFailed())
        return;

    if (act::isGaugeUpDemoFinishedMaybe())
        setFinished();
}

}  // namespace uking::action
