#include "Game/Actor/Action/actionForceMasterSwordFakeMode.h"

#include "Game/Actor/Damage/actDamageInfoMgr.h"

namespace uking::action {

ForceMasterSwordFakeMode::ForceMasterSwordFakeMode(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForceMasterSwordFakeMode::~ForceMasterSwordFakeMode() = default;

bool ForceMasterSwordFakeMode::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ForceMasterSwordFakeMode::oneShot_() {
    if (auto* mgr = uking::act::DamageInfoMgr::instance())
        mgr->setMasterSwordDisableTrueForm(true);
    return true;
}

void ForceMasterSwordFakeMode::loadParams_() {}

}  // namespace uking::action
