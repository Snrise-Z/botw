#pragma once

#include <basis/seadTypes.h>

namespace uking::action {

/// View of the object referenced by an EventELink delay-emit parameter's trailing pointer (which
/// the xlink2 header keeps private); the create action only sets the flag word at 0x20.
struct ELinkDelayEmitTarget {
    u8 _0[0x20];
    u32 mFlags;  // 0x20
};

}  // namespace uking::action
