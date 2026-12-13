#include "Game/ReplayFilePadInputDevice.h"

namespace uking {

ReplayFilePadInputDevice::~ReplayFilePadInputDevice() {
    if (mOwnsDocument) {
        delete mDocument;
        mDocument = nullptr;
    }
}

}  // namespace uking
