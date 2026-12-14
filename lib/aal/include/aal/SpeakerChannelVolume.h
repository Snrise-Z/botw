#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

/// Gain applied to each virtual speaker channel of a single sound source.
class SpeakerChannelVolume {
public:
    f32 mVolume[6];  // 0x00
};
KSYS_CHECK_SIZE_NX150(SpeakerChannelVolume, 0x18);

}  // namespace aal
