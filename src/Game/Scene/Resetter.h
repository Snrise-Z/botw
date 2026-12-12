#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace uking {

// TODO: incomplete. Only the singleton disposer is implemented so far.
class Resetter {
    SEAD_SINGLETON_DISPOSER(Resetter)

public:
    bool finishedReset();

private:
    u8 _20[0x390 - 0x20];
};
KSYS_CHECK_SIZE_NX150(Resetter, 0x390);

}  // namespace uking
