#pragma once

#include <container/seadOffsetList.h>
#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

class InputReplayRecorderMgrMaybe {
    SEAD_SINGLETON_DISPOSER(InputReplayRecorderMgrMaybe)

public:
    InputReplayRecorderMgrMaybe() { mDevices.initOffset(0x470); }
    virtual ~InputReplayRecorderMgrMaybe();

private:
    // Intrusive list of input devices; the element type is not decompiled yet.
    sead::OffsetList<void> mDevices;  // 0x28
};
KSYS_CHECK_SIZE_NX150(InputReplayRecorderMgrMaybe, 0x40);

}  // namespace uking
