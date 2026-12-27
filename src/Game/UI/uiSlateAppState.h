#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {
class Screen;
}

namespace uking::ui {

/// The state of the Sheikah Slate apps (map, album, ...).
class SlateAppState {
    SEAD_SINGLETON_DISPOSER(SlateAppState)

public:
    virtual ~SlateAppState();

    /// Resets the current app to the home app.
    void reset();

    /// Resets the current app to the home app after a game data reload.
    void resetForReload();

    /// Resets the picture book and album selection unless one of their screens blocks it.
    /// @return whether the selection was reset.
    bool tryResetSelection();

    /// Whether the selected app or an unlocked destination can be shown.
    bool isAppModeAvailable(s32 mode) const;

private:
    SlateAppState()
        : mCurrentApp(1), mPreviousApp(4), mRequestedApp(4), mSetAppOnOpen(false),
          mOpenAnimEnabled(true), mCloseAnimEnabled(false), mIsOpening(false), mIsDirty(false),
          mPendingApp(0), mPendingScreenId(0), mSelectedIndex(0) {}

    /// The app that is currently shown. 1 is the home app.
    s32 mCurrentApp;    // 0x28
    s32 mPreviousApp;   // 0x2c
    s32 mRequestedApp;  // 0x30
    /// Copied from the open request; whether the app should be switched on open.
    bool mSetAppOnOpen;      // 0x34
    bool mOpenAnimEnabled;   // 0x35
    bool mCloseAnimEnabled;  // 0x36
    bool mIsOpening;         // 0x37
    bool mIsDirty;           // 0x38
    u8 _39[3];               // 0x39
    s32 mPendingApp;         // 0x3c
    s32 mPendingScreenId;    // 0x40
    s32 mSelectedIndex;      // 0x44
};
KSYS_CHECK_SIZE_NX150(SlateAppState, 0x48);

}  // namespace uking::ui
