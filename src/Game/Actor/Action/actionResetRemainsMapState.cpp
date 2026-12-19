#include "Game/Actor/Action/actionResetRemainsMapState.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

ResetRemainsMapState::ResetRemainsMapState(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ResetRemainsMapState::~ResetRemainsMapState() = default;

bool ResetRemainsMapState::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ResetRemainsMapState::oneShot_() {
    uking::ui::resetRemainsMapState();
    return true;
}

void ResetRemainsMapState::loadParams_() {}

}  // namespace uking::action
