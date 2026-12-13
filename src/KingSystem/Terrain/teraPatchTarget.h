#pragma once

#include <basis/seadTypes.h>

namespace ksys::tera {

/// Identifies the thing a MapPatcher patches.
struct PatchTarget {
    u16 type;     // 0x00
    u16 subType;  // 0x02
};

}  // namespace ksys::tera
