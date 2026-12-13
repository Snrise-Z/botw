#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The game's UI manager (pause menu, HUD, map app, ...).
/// Not decompiled yet; only the layout needed by map markers is declared here.
class Manager {
    SEAD_SINGLETON_DISPOSER(Manager)
public:
    virtual ~Manager();

    /// Refreshes the state of the menu and of the camera mode.
    void updateMenuStateAndCameraMode();

    // The singleton disposer buffer is the first member, so fields start at 0x28.
    u8 _28[0x64c30 - 0x28];

    /// Bit flags. Only the two bits used by the map marker code are named so far.
    u16 _64c30;
    u8 mMapAppStateFlags;  // 0x64c32
    u8 _64c33;
    u8 _64c34;
    u8 _64c35;
    u8 _64c36;
    u8 _64c37;

    /// Menu state. The map app is open when this is 5.
    s32 mState;  // 0x64c38
};

}  // namespace uking::ui
