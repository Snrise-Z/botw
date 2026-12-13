#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// Manages the Stasis rune's frozen objects. Only the singleton machinery is decompiled so far.
class StasisMgr {
    SEAD_SINGLETON_DISPOSER(StasisMgr)
    StasisMgr() = default;

public:
    virtual ~StasisMgr();
};

}  // namespace uking
