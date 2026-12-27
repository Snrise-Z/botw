#include "Game/Actor/Action/actionEquipedAction.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"

namespace uking::action {

EquipedAction::EquipedAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void EquipedAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void EquipedAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void EquipedAction::loadParams_() {
    getDynamicParam(&mNodeName_d, "NodeName");
    getDynamicParam(&mRotOffset_d, "RotOffset");
    getDynamicParam(&mTransOffset_d, "TransOffset");
}

void EquipedAction::calc_() {
    ksys::act::ai::Action::calc_();
}

ksys::act::ModelBindInfo* EquipedAction::getWeaponModelBindInfo() {
    auto* actor = mActor;
    if (!sead::IsDerivedFrom<ksys::act::WeaponBase>(actor))
        return nullptr;
    return &static_cast<ksys::act::WeaponBase*>(actor)->mModelBindInfo;
}

void EquipedAction::applyRotTransOffsetToBindInfoMtx() {
    if (auto* bind = getWeaponModelBindInfo())
        bind->mMtx.makeRT(*mRotOffset_d * sead::Mathf::deg2rad(1.0f), *mTransOffset_d);
}

}  // namespace uking::action
