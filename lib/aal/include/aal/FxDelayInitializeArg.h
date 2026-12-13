#pragma once

#include "aal/FxInitializeArg.h"

namespace aal {

class FxDelayInitializeArg : public FxInitializeArg {
public:
    SEAD_RTTI_OVERRIDE(FxDelayInitializeArg, FxInitializeArg)

    FxDelayInitializeArg();
};
static_assert(sizeof(FxDelayInitializeArg) == 0x10, "aal::FxDelayInitializeArg size mismatch");

}  // namespace aal
