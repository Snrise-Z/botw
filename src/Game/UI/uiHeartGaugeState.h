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
};

/// Requests the heart gauge to be shown for the current life state.
void FUN_7100949d28();

}  // namespace uking::ui
