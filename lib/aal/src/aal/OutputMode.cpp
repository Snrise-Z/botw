#include "aal/OutputMode.h"

namespace aal {

// Reference the enum's text table here to keep its text_ function emitted in this translation unit.
const char* getOutputModeEnumText(s32 idx) {
    return OutputMode::text(idx);
}

}  // namespace aal
