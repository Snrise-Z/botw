#pragma once

#include <heap/seadDisposer.h>

namespace uking {

class SaveSystem {
    SEAD_SINGLETON_DISPOSER(SaveSystem)

public:
    virtual ~SaveSystem();
};

}  // namespace uking
