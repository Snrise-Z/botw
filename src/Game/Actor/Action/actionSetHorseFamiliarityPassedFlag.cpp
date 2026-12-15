#include "Game/Actor/Action/actionSetHorseFamiliarityPassedFlag.h"

#include "Game/Actor/Horse/actHorseMgr.h"

namespace uking::action {

SetHorseFamiliarityPassedFlag::SetHorseFamiliarityPassedFlag(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SetHorseFamiliarityPassedFlag::~SetHorseFamiliarityPassedFlag() = default;

bool SetHorseFamiliarityPassedFlag::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SetHorseFamiliarityPassedFlag::oneShot_() {
    if (auto* mgr = act::HorseMgr::instance())
        return mgr->setFamiliarityChecked();

    return false;
}

void SetHorseFamiliarityPassedFlag::loadParams_() {}

}  // namespace uking::action
