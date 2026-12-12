#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::mii {

class NFPThread;

/// Singleton that owns the heap and worker thread used to drive the NFC/amiibo ("NFP") device.
class NFP {
    SEAD_SINGLETON_DISPOSER(NFP)
public:
    NFP() = default;
    virtual ~NFP() = default;

    void init(sead::Heap* heap);
    void quitThread();

private:
    sead::Heap* mHeap = nullptr;   // 0x28
    NFPThread* mThread = nullptr;  // 0x30
    bool mIsInitialized = false;   // 0x38
};
KSYS_CHECK_SIZE_NX150(NFP, 0x40);

}  // namespace ksys::mii
