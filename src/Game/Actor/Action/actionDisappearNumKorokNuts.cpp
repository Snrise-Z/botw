#include "Game/Actor/Action/actionDisappearNumKorokNuts.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

DisappearNumKorokNuts::DisappearNumKorokNuts(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DisappearNumKorokNuts::~DisappearNumKorokNuts() = default;

bool DisappearNumKorokNuts::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DisappearNumKorokNuts::loadParams_() {}

bool DisappearNumKorokNuts::oneShot_() {
    return uking::ui::disappearNumKorokNuts();
}

}  // namespace uking::action
