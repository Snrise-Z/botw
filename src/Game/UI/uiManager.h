#pragma once

#include <heap/seadDisposer.h>
#include "Game/UI/uiPerCoreTextureData.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {
class LayoutEx;
}

namespace ksys::res {
class EntryFactoryBase;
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

    /// Opens the camera rune's menu (the picture-mode controls).
    void requestCameraMenuOpen();

    // The singleton disposer buffer is the first member, so fields start at 0x28.
    u8 _28[0x64b20 - 0x28];  // 0x28

    /// One texture per CPU core, used when decoding map tile textures.
    PerCoreTextureData mMapTileTextureData;  // 0x64b20

    /// One texture per CPU core, used when decoding picture (album/photo) textures.
    PerCoreTextureData mPictureTextureData;  // 0x64b40

    /// One texture per CPU core, used when decoding item icon textures.
    PerCoreTextureData mItemIconTextureData;  // 0x64b60

    u8 _64b80[0x64c24 - 0x64b80];  // 0x64b80

    /// Which UI menu mode is active: 0 means none, while already decompiled code treats 1..4 as
    /// a UI menu being open.
    u32 mMenuType;  // 0x64c24
    u32 _64c28;     // 0x64c28

    /// State of the menu open/close transition. 0 is closed, 1 means a menu open was requested.
    u32 mMenuState;  // 0x64c2c

    union {
        /// The UI state flags viewed as a 64-bit word (bits 32..63 reside in the bytes below).
        u64 mPauseMenuFlags;  // 0x64c30

        struct {
            /// Bit flags. Only the bits used by already decompiled code are named so far; 0x18
            /// hides the main screen gauges.
            u16 mStateFlags;  // 0x64c30

            u8 mMapAppStateFlags;  // 0x64c32
            u8 _64c33;
            u8 _64c34;
            u8 _64c35;
            u8 _64c36;
            u8 _64c37;
        };
    };

    /// Menu state. The map app is open when this is 5.
    s32 mState;  // 0x64c38

    u8 _64c3c[0x24];  // 0x64c3c

    /// Monotonically increasing game time used by UI code to schedule delayed actions.
    u32 mGameTime;  // 0x64c60

    u8 _64c64[0x65170 - 0x64c64];  // 0x64c64

    /// Entry factory used to create picture (album/photo) resources.
    ksys::res::EntryFactoryBase* mPictureEntryFactory;  // 0x65170
};

/// 0x7100aa948c: returns whether the main screen's HUD and gauges should be shown.
bool isMainScreenHudVisible();

/// 0x7100aa8f10: returns whether the main screen gauges should stay hidden.
bool isMainScreenGaugeHidden();

/// Returns whether an overlay screen (e.g. the pause menu) is currently open.
bool isOverlayScreenOpenMaybe();

/// 0x7100aa8f30: returns whether an event is currently playing on the main screen.
bool isEventPlaying();

/// 0x7100aa8e5c: returns whether an overlay screen is being opened or is already open.
bool isOverlayScreenOpeningOrOpenMaybe();

/// 0x7100a9ba78: returns whether the given equipment-changed flag is set.
bool isEquipChangedFlagSet(s32 flag);

/// 0x7100aa94c4: shows or hides the pane of the given layout.
/// @return whether the pane's visibility changed.
bool setWidgetPaneVisible(eui::LayoutEx* layout, bool visible);

}  // namespace uking::ui
