#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Result of trying to start a sound source.
enum class StartResult : s32 {
    Success = 0,
    Failed = 1,
    NotInitialized = 2,
    NoFreeSoundSource = 7,
    NoEmitter = 8,
    NoSpeakerBalanceUnifier = 9,
};

}  // namespace aal
