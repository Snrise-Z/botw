#pragma once

#include <heap/seadDisposer.h>

namespace uking::ui {

/// Manages the game's UI screens and their state.
class Manager {
    SEAD_SINGLETON_DISPOSER(Manager)
    Manager();
    virtual ~Manager();

public:
    void updateMenuStateAndCameraMode();
};

}  // namespace uking::ui
