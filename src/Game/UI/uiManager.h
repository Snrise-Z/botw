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

    // The singleton disposer buffer is the first member, so fields start at 0x28.
    u8 _28[0x64c24 - 0x28];  // 0x28

    s32 _64c24;            // 0x64c24
    s32 _64c28;            // 0x64c28
    s32 _64c2c;            // 0x64c2c
    u8 _64c30;             // 0x64c30
    u8 _64c31;             // 0x64c31
    u8 mMapAppStateFlags;  // 0x64c32
    u8 _64c33;
    u8 _64c34;
    u8 _64c35;
    u8 _64c36;
    u8 _64c37;

    /// Menu state. The map app is open when this is 5.
    s32 mState;  // 0x64c38
};

/// 0x7100aa948c: returns the byte of the UI manager's state that gates the HUD gauges.
bool x_11();

/// 0x7100aa8f10: returns whether the main screen gauges should stay hidden.
bool isMainScreenGaugeHidden();

}  // namespace uking::ui
