#pragma once

#include <basis/seadTypes.h>

#include "aal/SpeakerBalanceMode.h"

namespace aal {

class Interior;
class SpeakerChannelVolume;

/// Distributes the gain of a sound source over the virtual speaker channels. The calculator holds
/// no state; the caller passes the volume of the channel that is filled in.
class SpeakerBalanceCalculator {
public:
    /// How the front and center channels of a source without an interior are combined.
    /// The enumerator values come from the original code; the names are inferred.
    enum class Mode : u32 {
        Add = 0,  ///< Adds the gains of the front channels.
        Max = 1,  ///< Keeps the louder of the front channels.
    };

    static void calculate(SpeakerChannelVolume* balance, f32 volume, u32 angle_idx,
                          f32 distance_ratio, f32 spread, f32 lfe, const Interior* interior,
                          Mode mode, SpeakerBalanceMode balance_mode);
};

}  // namespace aal
