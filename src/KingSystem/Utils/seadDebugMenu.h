#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

class Viewport;
class DebugMenuPageBase;

/// A debug menu.
class DebugMenu {
public:
    DebugMenu();
    virtual ~DebugMenu();

    /// Makes `page` the page that is currently displayed.
    void changePage(DebugMenuPageBase* page, bool enable);

    /// Sets the viewport that the menu is rendered in.
    void setViewport(const Viewport* viewport);

private:
    // 0x08: not decompiled yet.
    u8 _8[0x218];
};
KSYS_CHECK_SIZE_NX150(DebugMenu, 0x220);

}  // namespace sead
