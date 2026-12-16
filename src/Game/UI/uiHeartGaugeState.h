#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

/// The state backing the main screen's heart gauge.
/// Not decompiled yet; only the singleton machinery is declared here.
class HeartGaugeState {
    SEAD_SINGLETON_DISPOSER(HeartGaugeState)
public:
    virtual ~HeartGaugeState();

    /// Sets the display flags the heart gauge starts the game with.
    void setInitialDisplayFlags();
};

}  // namespace uking::ui
