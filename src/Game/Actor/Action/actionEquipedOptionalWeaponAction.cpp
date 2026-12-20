#define EQUIPED_OPTIONAL_WEAPON_ACTION_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/Action/actionEquipedOptionalWeaponAction.h"

namespace uking::action {

EquipedOptionalWeaponAction::EquipedOptionalWeaponAction(const InitArg& arg) : BindAction(arg) {}

EquipedOptionalWeaponAction::~EquipedOptionalWeaponAction() = default;

}  // namespace uking::action
