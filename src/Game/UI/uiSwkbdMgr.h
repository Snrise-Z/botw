#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

/// Manages the software keyboard (text input) screens.
/// Not decompiled yet; only the parts used by uking::ui::Manager::init are declared here.
class SwkbdMgr {
    SEAD_SINGLETON_DISPOSER(SwkbdMgr)
public:
    virtual ~SwkbdMgr();

    void init();
};

}  // namespace uking::ui
