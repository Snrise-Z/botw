#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::tera {

/// The second vertex attribute of an aperture map tile; its meaning is still unknown.
struct ApertureMapAttribute {
    u64 _0;  // 0x00
    u64 _8;  // 0x08
};
KSYS_CHECK_SIZE_NX150(ApertureMapAttribute, 0x10);

}  // namespace ksys::tera
