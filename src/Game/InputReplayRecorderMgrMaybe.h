#pragma once

#include <container/seadOffsetList.h>
#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

class PadInputDevice;

class InputReplayRecorderMgrMaybe {
    SEAD_SINGLETON_DISPOSER(InputReplayRecorderMgrMaybe)

public:
    InputReplayRecorderMgrMaybe() { mDevices.initOffset(0x470); }
    virtual ~InputReplayRecorderMgrMaybe();

private:
    // Intrusive list of input devices; the list node lives at offset 0x470 inside the device.
    sead::OffsetList<PadInputDevice> mDevices;  // 0x28
};
KSYS_CHECK_SIZE_NX150(InputReplayRecorderMgrMaybe, 0x40);

}  // namespace uking
