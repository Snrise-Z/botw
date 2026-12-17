#pragma once

#include <container/seadOffsetList.h>
#include <heap/seadDisposer.h>

#include "Game/PadInputDevice.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking {

class ReplayFilePadInputDevice;
class ReplayXmlWriter;

/// Keeps track of the input devices that the replay recorder feeds with recorded input.
class InputReplayRecorderMgrMaybe {
    SEAD_SINGLETON_DISPOSER(InputReplayRecorderMgrMaybe)

public:
    InputReplayRecorderMgrMaybe() { mDevices.initOffset(0x470); }
    virtual ~InputReplayRecorderMgrMaybe();

    /// Does nothing; the replay devices are added to the list by the code that creates them.
    void initStubbed(sead::Heap* heap);

    /// Removes \a device from the managed list.
    void removeFromList(PadInputDevice* device);

    /// Adds the device to the managed list unless a device of the same type is already listed.
    void addDeviceIfAbsent(ReplayFilePadInputDevice* device);
    void addDeviceIfAbsent(ReplayXmlWriter* device);

private:
    /// Intrusive list of input devices; the list node is embedded in PadInputDevice at 0x470.
    sead::OffsetList<PadInputDevice> mDevices;  // 0x28
};
KSYS_CHECK_SIZE_NX150(InputReplayRecorderMgrMaybe, 0x40);

}  // namespace uking
