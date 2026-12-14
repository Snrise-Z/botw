#include "Game/Actor/Action/actionSetDispStaminaGauge.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

SetDispStaminaGauge::SetDispStaminaGauge(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetDispStaminaGauge::~SetDispStaminaGauge() = default;

bool SetDispStaminaGauge::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SetDispStaminaGauge::oneShot_() {
    uking::ui::setStaminaGaugeDisplayFlag(mIsDisplay_d && *mIsDisplay_d);
    uking::ui::setStaminaGaugeDisplayExFlag(mIsDisplayEx_d && *mIsDisplayEx_d);
    return true;
}

void SetDispStaminaGauge::loadParams_() {
    getDynamicParam(&mIsDisplay_d, "IsDisplay");
    getDynamicParam(&mIsDisplayEx_d, "IsDisplayEx");
}

}  // namespace uking::action
