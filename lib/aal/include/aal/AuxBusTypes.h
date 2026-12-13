#pragma once

#include <prim/seadEnum.h>

namespace aal {

/// The aux bus a control object belongs to.
SEAD_ENUM(BusType, Main, AuxA, AuxB, AuxC);

/// The output device a control object targets.
SEAD_ENUM(DeviceType, TV);

}  // namespace aal
