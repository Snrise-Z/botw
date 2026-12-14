#pragma once

#include <basis/seadTypes.h>

#include "Game/Actor/Action/actionELinkDelayEmitTarget.h"

namespace uking::action {

/// View of the trailing part of EventELink's delay-emit parameter (whose members are private in
/// the xlink2 header): the target pointer at 0xf8.
struct EventELinkDelayEmitTail {
    u8 _0[0xf8];
    ELinkDelayEmitTarget* mTarget;  // 0xf8
};

}  // namespace uking::action
