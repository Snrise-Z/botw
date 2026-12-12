#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// Information about the player's last save position, as stored in the game data flags.
class PlayerSavePosInfo {
public:
    /// Fills in the map type, map name, position and player yaw saved in the game data flags.
    /// The map type and map name are written to the caller-provided buffers.
    void get(sead::FixedSafeString<32>& map_type, sead::FixedSafeString<32>& map_name, bool is_aoc);

    sead::SafeString mMapType;  // 0x00
    sead::SafeString mMapName;  // 0x10
    sead::Vector3f mPos;        // 0x20
    f32 mAngleYDegree;          // 0x2c
    bool mIsAoc;                // 0x30
};
KSYS_CHECK_SIZE_NX150(PlayerSavePosInfo, 0x38);

}  // namespace uking
