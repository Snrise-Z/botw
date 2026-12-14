#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

class MovieDecoderPlayer;

class MovieDecoderMgrMaybe {
    MovieDecoderMgrMaybe() = default;
    SEAD_SINGLETON_DISPOSER(MovieDecoderMgrMaybe)

private:
    // Owned decoder player, allocated from a heap that is itself owned by this manager.
    MovieDecoderPlayer* mDecoderPlayer = nullptr;  // 0x20
    sead::Heap* mHeap = nullptr;                   // 0x28
};
KSYS_CHECK_SIZE_NX150(MovieDecoderMgrMaybe, 0x30);

}  // namespace ksys
