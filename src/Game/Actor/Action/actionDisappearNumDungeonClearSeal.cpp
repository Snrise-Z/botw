#include "Game/Actor/Action/actionDisappearNumDungeonClearSeal.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

DisappearNumDungeonClearSeal::DisappearNumDungeonClearSeal(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

DisappearNumDungeonClearSeal::~DisappearNumDungeonClearSeal() = default;

bool DisappearNumDungeonClearSeal::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DisappearNumDungeonClearSeal::loadParams_() {}

bool DisappearNumDungeonClearSeal::oneShot_() {
    return uking::ui::disappearNumDungeonClearSeal();
}

}  // namespace uking::action
