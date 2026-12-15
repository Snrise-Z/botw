#include "Game/ReplayDeviceHolder.h"

#include "Game/InputReplayRecorderMgrMaybe.h"
#include "Game/PadInputDevice.h"

namespace uking {

ReplayDeviceHolder::ReplayDeviceHolder() = default;

ReplayDeviceHolder::~ReplayDeviceHolder() {
    if (mFlags & 1) {
        InputReplayRecorderMgrMaybe::instance()->removeFromList(mDevice);
        mFlags &= ~1u;
    }

    if (mDevice != nullptr) {
        delete mDevice;
        mDevice = nullptr;
    }
}

}  // namespace uking
