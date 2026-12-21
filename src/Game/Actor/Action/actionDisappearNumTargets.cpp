#include "Game/Actor/Action/actionDisappearNumTargets.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

DisappearNumTargets::DisappearNumTargets(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DisappearNumTargets::~DisappearNumTargets() = default;

bool DisappearNumTargets::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DisappearNumTargets::loadParams_() {}

bool DisappearNumTargets::oneShot_() {
    uking::ui::closeMiniGameNumTargetsPart();
    return true;
}

}  // namespace uking::action
