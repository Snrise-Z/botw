#include "Game/Actor/Action/actionEquipedWithScale.h"

namespace uking::action {

EquipedWithScale::EquipedWithScale(const InitArg& arg) : EquipedAction(arg) {}

EquipedWithScale::~EquipedWithScale() = default;

void EquipedWithScale::enter_(ksys::act::ai::InlineParamPack* params) {
    EquipedAction::enter_(params);

    if (auto* bind_info = getWeaponModelBindInfo())
        bind_info->mBindType = 2;
}

}  // namespace uking::action
