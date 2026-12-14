#pragma once

#include <prim/seadEnum.h>

namespace aal {

/// Measurements for the final output. Only the VUMeterMode enum is modelled here.
class FinalOutputMeasure {
public:
    // clang-format off
    // The enum text is stringized verbatim, so the separators must not have spaces.
    SEAD_ENUM(VUMeterMode, RMS,EBU,DAT,EBU_Broadcast,SMPTE)
    // clang-format on
};

}  // namespace aal
