#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

/// Creates the heap that UI resources are allocated from.
sead::Heap* createUiHeap(sead::Heap* parent);
/// Returns the heap UI resources are allocated from.
sead::Heap* getHeap();

/// The game's UI manager (pause menu, HUD, map app, ...).
/// Not decompiled yet; only the layout needed by already decompiled code is declared here.
class Manager {
    SEAD_SINGLETON_DISPOSER(Manager)

public:
    virtual ~Manager();

    void init(sead::Heap* heap);

    /// Refreshes the state of the menu and of the camera mode.
    void updateMenuStateAndCameraMode();

    // The singleton disposer buffer is the first member, so fields start at 0x28.
    u8 _28[0x64c24 - 0x28];
    u32 _64c24;  // 0x64c24
    u32 _64c28;  // 0x64c28
    u32 _64c2c;  // 0x64c2c

    /// Bit flags. Only the bits used by already decompiled code are named so far.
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

/// 0x7100aa948c: returns the byte of the UI manager's state that gates the HUD gauges.
bool x_11();

/// 0x7100aa8f10: returns whether the main screen gauges should stay hidden.
bool isMainScreenGaugeHidden();

}  // namespace uking::ui
