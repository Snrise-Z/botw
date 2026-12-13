#pragma once

#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The "EquipDisplayChild" AI tree variable: the weapon actor that is currently being
/// displayed on an equip stand. It is shared between EquipDisplayCreate and EquipDisplay.
class EquipDisplayChild : public uking::AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(EquipDisplayChild, uking::AITreeVariableBase)
public:
    /* 0x08 */ ksys::act::BaseProcLink mLink;
};
KSYS_CHECK_SIZE_NX150(EquipDisplayChild, 0x18);

}  // namespace uking::act
