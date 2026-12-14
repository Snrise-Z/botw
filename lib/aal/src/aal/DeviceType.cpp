#include "aal/DeviceType.h"

namespace aal {

// Reference the enum's text table here to keep its text_ function emitted in this translation unit.
const char* getDeviceTypeEnumText(s32 idx) {
    return DeviceType::text(idx);
}

}  // namespace aal
