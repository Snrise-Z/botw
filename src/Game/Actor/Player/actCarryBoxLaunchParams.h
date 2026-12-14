#pragma once

#include "KingSystem/Utils/Types.h"

namespace uking {

/// Tuning values used by PlayerCarryBoxMgr. The first entries are the put marker parameters handled
/// by the other implementations of the manager.
struct CarryBoxLaunchParams {
    f32 _00[9];                           // 0x00
    f32 put_launch_height_min;            // 0x24
    f32 put_launch_height_max;            // 0x28
    f32 put_launch_gravity_min;           // 0x2c
    f32 launch_gravity;                   // 0x30
    f32 launch_horizontal_scale;          // 0x34
    f32 scatter_launch_horizontal_scale;  // 0x38
    f32 put_offset_scale;                 // 0x3c
    f32 put_offset_x;                     // 0x40
    f32 put_offset_y;                     // 0x44
    f32 put_offset_z;                     // 0x48
};
KSYS_CHECK_SIZE_NX150(CarryBoxLaunchParams, 0x4c);

}  // namespace uking
