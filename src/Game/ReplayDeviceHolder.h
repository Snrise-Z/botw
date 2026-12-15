#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/PadInputDevice.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Owns a device and tracks whether it has been registered with the input replay manager.
class ReplayDeviceHolder {
    SEAD_RTTI_BASE(ReplayDeviceHolder)
    friend class ReplayableController;

public:
    ReplayDeviceHolder();
    virtual ~ReplayDeviceHolder();

private:
    /* 0x08 */ u32 mFlags{};
    /* 0x10 */ PadInputDevice* mDevice{};
};
KSYS_CHECK_SIZE_NX150(ReplayDeviceHolder, 0x18);

}  // namespace uking
