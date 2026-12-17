#include "Game/InputReplayRecorderMgrMaybe.h"

#include "Game/ReplayFilePadInputDevice.h"
#include "Game/ReplayXmlWriter.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(InputReplayRecorderMgrMaybe)

InputReplayRecorderMgrMaybe::~InputReplayRecorderMgrMaybe() = default;

// The original implementation is empty; the replay devices are added to the list by the code that
// creates them.
void InputReplayRecorderMgrMaybe::initStubbed(sead::Heap* heap) {}

void InputReplayRecorderMgrMaybe::removeFromList(PadInputDevice* device) {
    mDevices.erase(device);
}

void InputReplayRecorderMgrMaybe::addDeviceIfAbsent(ReplayFilePadInputDevice* device) {
    for (PadInputDevice& listed : mDevices) {
        if (sead::DynamicCast<ReplayFilePadInputDevice>(&listed))
            return;
    }

    mDevices.pushBack(device);
}

void InputReplayRecorderMgrMaybe::addDeviceIfAbsent(ReplayXmlWriter* device) {
    for (PadInputDevice& listed : mDevices) {
        if (sead::DynamicCast<ReplayXmlWriter>(&listed))
            return;
    }

    mDevices.pushBack(device);
}

}  // namespace uking
