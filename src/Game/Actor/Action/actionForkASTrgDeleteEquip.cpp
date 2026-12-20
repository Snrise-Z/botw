#include "Game/Actor/Action/actionForkASTrgDeleteEquip.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::action {

ForkASTrgDeleteEquip::ForkASTrgDeleteEquip(const InitArg& arg) : ForkASTrgDelete(arg) {}

ForkASTrgDeleteEquip::~ForkASTrgDeleteEquip() = default;

void ForkASTrgDeleteEquip::loadParams_() {
    ForkASTrgDelete::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

void ForkASTrgDeleteEquip::deleteTarget() {
    if (auto* weapon = uking::ai::getEquippedWeaponChecked(mActor, *mWeaponIdx_s))
        weapon->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
}

}  // namespace uking::action
