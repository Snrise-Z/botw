#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The sensor attack information that was collected by the target sensor. The entries are owned
/// by the target sensor; ActorAtk only reads the number of collected infos.
struct SensorAttackInfoList {
    /* 0x000 */ SensorAttackInfo mAttackInfos[8];
    /* 0x800 */ s16 mNumSensorAttackInfos;
    /* 0x802 */ bool mHasSensorAttackHit;
    /* 0x804 */ u32 _804;
    /// Hit history and its entries; not read by ActorAtk itself yet.
    /* 0x808 */ u8 _808[0x8e0 - 0x808];
};
KSYS_CHECK_SIZE_NX150(SensorAttackInfoList, 0x8e0);

}  // namespace uking::act
