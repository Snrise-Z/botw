#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadTypedBitFlag.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The base class of the gel (Chuchu) enemies. Only the layout up to the flag byte used by the
/// reaction and eye-control AIs is modelled.
class GelEnemy : public Enemy {
    SEAD_RTTI_OVERRIDE(GelEnemy, Enemy)
public:
    /// Things that can be disabled on the gel enemy for a while.
    enum class Flag : u8 {
        /// Stops the body from rolling along the movement direction.
        DisableBodyRoll = 1 << 0,
        /// Stops the eyes from following the target.
        DisableEyeControl = 1 << 1,
    };

    explicit GelEnemy(const ksys::act::BaseProc::CreateArg& arg);
    ~GelEnemy() override;

protected:
    // Fields between the enemy base and the flag byte are not modelled yet.
    u8 _14c8[0x1678 - 0x14c8];  // 0x14c8

public:
    sead::TypedBitFlag<Flag> mFlags;  // 0x1678

protected:
    u8 _1679[0x1680 - 0x1679];  // 0x1679
};
KSYS_CHECK_SIZE_NX150(GelEnemy, 0x1680);

}  // namespace uking::act
