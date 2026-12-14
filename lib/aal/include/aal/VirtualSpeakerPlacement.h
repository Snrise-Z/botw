#pragma once

#include <prim/seadEnum.h>

namespace aal {

/// Where the virtual (simulated) surround speakers are anchored. Only the default value is
/// observable from the decompiled code so far, so the remaining enumerators are unnamed.
SEAD_ENUM(VirtualSpeakerPlacement, Default);

}  // namespace aal
