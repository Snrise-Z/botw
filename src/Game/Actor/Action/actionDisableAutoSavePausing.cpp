#include "Game/Actor/Action/actionDisableAutoSavePausing.h"

#include "Game/Save/SaveSystem.h"

namespace uking::action {

DisableAutoSavePausing::DisableAutoSavePausing(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DisableAutoSavePausing::~DisableAutoSavePausing() = default;

bool DisableAutoSavePausing::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DisableAutoSavePausing::loadParams_() {}

bool DisableAutoSavePausing::oneShot_() {
    SaveSystem::instance()->mFlags1a50 &= ~0x4u;
    return true;
}

}  // namespace uking::action
