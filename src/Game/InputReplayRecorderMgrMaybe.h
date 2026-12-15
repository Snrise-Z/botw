#pragma once

#include <container/seadOffsetList.h>
#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking {

class ReplayFilePadInputDevice;
class ReplayXmlWriter;

class InputReplayRecorderMgrMaybe {
    SEAD_SINGLETON_DISPOSER(InputReplayRecorderMgrMaybe)

public:
    InputReplayRecorderMgrMaybe() { mDevices.initOffset(0x470); }
    virtual ~InputReplayRecorderMgrMaybe();

    void initStubbed(sead::Heap* heap);
    void removeFromList(void* device);

    /// Adds the device to the managed list unless it is already present.
    void addDeviceIfAbsent(ReplayFilePadInputDevice* device);
    void addDeviceIfAbsent(ReplayXmlWriter* device);

private:
    // Intrusive list of input devices; the element type is not decompiled yet.
    sead::OffsetList<void> mDevices;  // 0x28
};
KSYS_CHECK_SIZE_NX150(InputReplayRecorderMgrMaybe, 0x40);

}  // namespace uking
