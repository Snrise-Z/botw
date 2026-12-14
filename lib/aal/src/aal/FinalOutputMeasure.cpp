#include "aal/FinalOutputMeasure.h"

namespace aal {

// Reference the enum's text table here to keep its text_ function emitted in this translation unit.
const char* getVUMeterModeEnumText(s32 idx) {
    return FinalOutputMeasure::VUMeterMode::text(idx);
}

}  // namespace aal
