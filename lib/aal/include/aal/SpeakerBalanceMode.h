#pragma once

#include <prim/seadEnum.h>

namespace aal {

/// How a sound source's speaker balance is computed for a given output mode. The enum has no
/// text_ table in the binary, so the enumerator names are not recoverable from it.
SEAD_ENUM(SpeakerBalanceMode, Normal, Disabled);

}  // namespace aal
