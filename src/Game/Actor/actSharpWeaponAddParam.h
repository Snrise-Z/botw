#pragma once

#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// AI tree variable that carries the weapon modifier that should be applied to a newly created
/// sharp weapon.
class SharpWeaponAddParam : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(SharpWeaponAddParam, AITreeVariableBase)
public:
    ~SharpWeaponAddParam() override = default;

    act::WeaponModifierInfo mModifierInfo;  // 0x08
};
KSYS_CHECK_SIZE_NX150(SharpWeaponAddParam, 0x10);

}  // namespace uking
