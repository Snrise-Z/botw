#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

// TODO: incomplete.
class MovieDecoderMgrMaybe {
    MovieDecoderMgrMaybe() = default;
    SEAD_SINGLETON_DISPOSER(MovieDecoderMgrMaybe)

private:
    u64 _20 = 0;  // 0x20
    u64 _28 = 0;  // 0x28
};
KSYS_CHECK_SIZE_NX150(MovieDecoderMgrMaybe, 0x30);

}  // namespace ksys
