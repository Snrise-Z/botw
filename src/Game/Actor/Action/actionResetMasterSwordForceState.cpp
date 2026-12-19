#include "Game/Actor/Action/actionResetMasterSwordForceState.h"

#include "Game/Actor/Damage/actDamageInfoMgr.h"

namespace uking::action {

ResetMasterSwordForceState::ResetMasterSwordForceState(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ResetMasterSwordForceState::~ResetMasterSwordForceState() = default;

bool ResetMasterSwordForceState::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ResetMasterSwordForceState::oneShot_() {
    if (auto* mgr = act::DamageInfoMgr::instance())
        mgr->setMasterSwordDisableTrueForm(false);
    return true;
}

void ResetMasterSwordForceState::loadParams_() {}

}  // namespace uking::action
