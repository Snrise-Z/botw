#pragma once

#include <basis/seadTypes.h>
#include <controller/seadControllerAddon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

class NinSixAxisSensorAddon : public ControllerAddon {
    SEAD_RTTI_OVERRIDE(NinSixAxisSensorAddon, ControllerAddon)

public:
    NinSixAxisSensorAddon(Controller* controller, bool is_left);
    ~NinSixAxisSensorAddon() override;

    bool calc() override;

private:
    u8 _28[0x4b8 - 0x28];  // 0x28
};
KSYS_CHECK_SIZE_NX150(NinSixAxisSensorAddon, 0x4b8);

}  // namespace sead
