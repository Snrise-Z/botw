#pragma once

#include <container/seadListImpl.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadDebugMenuItemList.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

class DebugMenu;
class DebugMenuSkinBase;
class DebugMenuItemBase;
class DrawContext;

/// A page of a debug menu.
class DebugMenuPageBase {
public:
    DebugMenuPageBase(s32 pageType, const SafeStringBase<char>& name);

    virtual ~DebugMenuPageBase();

    SEAD_RTTI_BASE(DebugMenuPageBase)

    virtual s32 calc();
    virtual void draw(DrawContext* context);
    virtual void dump();

    /// Pauses or resumes updates of this page.
    virtual void setPause(bool pause);

    /// Number of entries on this page.
    virtual s32 getItemSize_() const = 0;

    /// Entry at the given index, or null if the index is out of range.
    virtual DebugMenuItemBase* getNthItem_(s32 index) = 0;

    /// Index of the given entry, or -1 if it is not on this page.
    virtual s32 getIndexOf_(DebugMenuItemBase* item) = 0;

    /// Entry that follows the given entry, or null if it is the last one.
    virtual DebugMenuItemBase* getNextItem_(DebugMenuItemBase* item) = 0;

    /// Closest enclosing entry of the given entry, or null if there is none.
    virtual DebugMenuItemBase* getParentItem_(DebugMenuItemBase* item) = 0;

    /// Makes the entry at `index` the selected one.
    void setCurrentItemIndex(s32 index);

    DebugMenuItemList& getItems() { return mItems; }

protected:
    friend class DebugMenu;

    // 0x08: not decompiled yet.
    u8 _8[0x18];

    /// Node in the menu's list of pages.
    sead::ListNode mListNode;  // 0x20

    /// Node in the menu's navigation stack.
    sead::ListNode mActiveListNode;  // 0x30

    /// Menu this page belongs to; null while the page is not appended to a menu.
    DebugMenu* mDebugMenu;  // 0x40

    // 0x48: not decompiled yet.
    u8 _48[0x18];

    /// Skin that the page is drawn with.
    DebugMenuSkinBase* mSkin;  // 0x60

    // 0x68: not decompiled yet.
    u8 _68[0x98];

    /// The entries on this page, in the order they are displayed.
    DebugMenuItemList mItems;  // 0x100
};
KSYS_CHECK_SIZE_NX150(DebugMenuPageBase, 0x118);

}  // namespace sead
