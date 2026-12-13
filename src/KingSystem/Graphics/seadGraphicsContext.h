#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

class GraphicsContext {
public:
    GraphicsContext();

private:
    u8 _00[0x78];
};
KSYS_CHECK_SIZE_NX150(GraphicsContext, 0x78);

}  // namespace sead
