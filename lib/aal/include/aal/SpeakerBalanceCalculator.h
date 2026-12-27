#pragma once

#include <basis/seadTypes.h>

#include "aal/SpeakerBalanceMode.h"

namespace aal {

class Interior;
class SpeakerChannelVolume;

/// Distributes a source's gain over the virtual speaker channels.
class SpeakerBalanceCalculator {
public:
    /// How a source's contribution is combined with the existing gain on each channel.
    enum class Mode : u32 {
        Add = 0,
        Max = 1,
    };

    static void calculate(SpeakerChannelVolume* balance, f32 volume, u32 angle, f32 distanceRatio,
                          f32 spread, f32 lfe, const Interior* interior, Mode mode,
                          SpeakerBalanceMode balanceMode);

private:
    /// Inclusive angle indices, measured clockwise from the front right speaker.
    /// A reversed interval denotes an unused section.
    struct AngleSection {
        u32 start = 0xffffffff;
        u32 end = 0;

        bool calcOverlap(const AngleSection& window, f32 step, f32* weight, f32* ratio) const;
    };

    static AngleSection getSpeakerSection_(const Interior& interior, s32 index);
    static f32 makeSpreadSections_(AngleSection* windows, u32 angle, f32 left, f32 right);
    static void calcSpeakerBalanceFromAngleNoSpread_(SpeakerChannelVolume* balance, u32 angle,
                                                     f32 volume, const Interior& interior,
                                                     Mode mode, SpeakerBalanceMode balanceMode);
    static void calcSpeakerBalanceFromAngleNoSpreadStereo_(SpeakerChannelVolume* balance, u32 angle,
                                                           f32 volume, Mode mode,
                                                           SpeakerBalanceMode balanceMode);
    static void calcSpeakerBalanceFromAngleSpread_(SpeakerChannelVolume* balance, u32 angle,
                                                   f32 left, f32 right, f32 volume,
                                                   const Interior& interior, Mode mode,
                                                   SpeakerBalanceMode balanceMode);
    static void calcSpeakerBalanceFromAngleSpreadStereo_(SpeakerChannelVolume* balance, u32 angle,
                                                         f32 left, f32 right, f32 volume, Mode mode,
                                                         SpeakerBalanceMode balanceMode);
    static void calcSpread_(f32* first, f32* second, const AngleSection& section,
                            const AngleSection* windows, f32 step, SpeakerBalanceMode balanceMode);
};

}  // namespace aal
