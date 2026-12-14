#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

// Declarations for sead types that are used by the game but are missing from the pinned sead
// submodule. Keep them here until sead gains them upstream.

namespace sead {

class Viewport;

/// A single entry of a debug menu page.
class DebugMenuItemBase {
public:
    SEAD_RTTI_BASE(DebugMenuItemBase)

    virtual ~DebugMenuItemBase() = default;

    // 0x08: not decompiled yet.
    u8 _8[0x10];

    /// Label displayed for this entry.
    sead::FixedSafeString<100> mName;  // 0x18
};

/// An entry of a debug menu page, as stored in the page's list of items.
class DebugMenuItem : public DebugMenuItemBase, public sead::ListNode {
public:
    DebugMenuItem();
    ~DebugMenuItem() override = default;
};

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
