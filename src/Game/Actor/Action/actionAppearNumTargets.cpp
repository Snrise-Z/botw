#include "Game/Actor/Action/actionAppearNumTargets.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

AppearNumTargets::AppearNumTargets(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AppearNumTargets::~AppearNumTargets() = default;

bool AppearNumTargets::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool AppearNumTargets::oneShot_() {
    uking::ui::appearNumTargets(mGameDataIntTargetCounter_d);
    return true;
}

void AppearNumTargets::loadParams_() {
    getDynamicParam(&mGameDataIntTargetCounter_d, "GameDataIntTargetCounter");
}

}  // namespace uking::action
