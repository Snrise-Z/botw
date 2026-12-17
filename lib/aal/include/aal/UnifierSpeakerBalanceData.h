#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

/// The channel gains of one precomputed speaker balance, stored on the 0..255 scale of
/// UnifierSpeakerBalanceTable. The channel order is the output order of the mixer:
/// front left, front right, rear left, rear right and center.
class UnifierSpeakerBalanceData {
public:
    u8 mVolume[5];  // 0x00
};
KSYS_CHECK_SIZE_NX150(UnifierSpeakerBalanceData, 0x5);

}  // namespace aal
