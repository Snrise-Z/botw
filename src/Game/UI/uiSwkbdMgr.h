#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

/// Manages the software keyboard (text input) screens.
/// Not decompiled yet; only the parts used by uking::ui::Manager::init are declared here.
class SwkbdMgr {
    SEAD_SINGLETON_DISPOSER(SwkbdMgr)
public:
    virtual ~SwkbdMgr();

    void init();

    /// Shows the software keyboard. @a type selects the keyboard layout; @a flag enables an
    /// auxiliary behaviour (it clears the previous input when set).
    /// The body (0x71009859c8) has not been decompiled yet; only its signature is known.
    void show(s32 type, bool flag);
    /// @return whether the player has confirmed the keyboard input.
    /// The body (0x7100985c54) has not been decompiled yet; only its signature is known.
    bool isInputDecided();
    /// Applies the entered text as the new horse name.
    /// The body (0x7100985ca8) has not been decompiled yet; only its signature is known.
    void applyHorseNewName();
    /// @return whether the player has cancelled the keyboard input.
    /// The body (0x7100985c84) has not been decompiled yet; only its signature is known.
    bool isCanceled();
};

}  // namespace uking::ui
