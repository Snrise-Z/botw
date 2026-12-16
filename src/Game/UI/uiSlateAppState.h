#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

/// The state of the Sheikah Slate apps (map, album, ...).
/// Not decompiled yet; only the singleton machinery is declared here.
class SlateAppState {
    SEAD_SINGLETON_DISPOSER(SlateAppState)
public:
    virtual ~SlateAppState();
};

/// Creates the singleton and initialises the initial screen.
void createSlateAppStateInstance(sead::Heap* heap);

/// Resets the state to the home app.
void resetSlateAppStateMaybe();

}  // namespace uking::ui
