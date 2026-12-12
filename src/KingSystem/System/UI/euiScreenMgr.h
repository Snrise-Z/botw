#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/euiScreen.h"

namespace eui {

/// Holds every loaded UI screen, indexed by screen id.
class ScreenMgr {
public:
    static ScreenMgr* instance() { return sInstance; }

    /// Returns the screen with the given id, or the null entry if the id is out of range.
    Screen* getScreen(s32 idx) const {
        if (idx < mNumScreens)
            return mScreens[idx];
        return mScreens[0];
    }

private:
    u8 _0[0x28];        // vtable and singleton disposer
    u32 mNumScreens;    // 0x28
    Screen** mScreens;  // 0x30

    static ScreenMgr* sInstance;
};

}  // namespace eui
