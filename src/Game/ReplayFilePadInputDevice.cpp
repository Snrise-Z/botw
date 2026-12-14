#include "Game/ReplayFilePadInputDevice.h"

namespace uking {

ReplayFilePadInputDevice::ReplayFilePadInputDevice() = default;

ReplayFilePadInputDevice::~ReplayFilePadInputDevice() {
    if (mOwnsDocument) {
        delete mDocument;
        mDocument = nullptr;
    }
}

void ReplayFilePadInputDevice::sampleInputsFromCallbacks() {
    mOwnsDocument = false;
    PadInputDevice::sampleInputsFromCallbacks();
}

}  // namespace uking
