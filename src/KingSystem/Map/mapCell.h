#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::map {

/// The placement map cell (grid column and row) that a world position lies in, along with the
/// position's offset from the cell's origin.
struct MapCell {
    s32 column;
    s32 row;
    f32 offsetX;
    f32 offsetZ;
};
KSYS_CHECK_SIZE_NX150(MapCell, 0x10);

}  // namespace ksys::map
