#pragma once

#include <prim/seadEnum.h>

namespace aal {

/// The kind of speaker layout an interior models.
SEAD_ENUM(InteriorType, Invalid, Stereo, Surround5point1ch, Surround4point1ch, Square, Wide);

}  // namespace aal
