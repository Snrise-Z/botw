#pragma once

#include <prim/seadEnum.h>

namespace aal {

/// How a sound source is allowed to be virtualised.
SEAD_ENUM(VirtualizeMode, Disable, Enable, Auto, Force, AutoKeepPosition);

}  // namespace aal
