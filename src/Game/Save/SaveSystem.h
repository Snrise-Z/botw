#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

class SaveSystem {
    SEAD_SINGLETON_DISPOSER(SaveSystem)

    SaveSystem();
    virtual ~SaveSystem();

public:
    void calc();

private:
    u8 _28[0x1ed0];
};
KSYS_CHECK_SIZE_NX150(SaveSystem, 0x1ef8);

}  // namespace uking
