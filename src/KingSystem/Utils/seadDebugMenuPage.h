#pragma once

#include <container/seadListImpl.h>

#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadDebugMenu.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

/// The list of entries of a debug menu page. This exposes the accessors of sead::ListImpl that
/// are protected so that callers can walk the list.
class DebugMenuItemList : public sead::ListImpl {
public:
    /// First node of the list; the sentinel if the list is empty.
    sead::ListNode* first() const { return mStartEnd.next(); }

    /// Node that terminates the list.
    sead::ListNode* end() const { return const_cast<sead::ListNode*>(&mStartEnd); }

    s32 indexOf(const sead::ListNode* node) const { return sead::ListImpl::indexOf(node); }
};

/// A page of a debug menu.
class DebugMenuPageBase {
public:
    SEAD_RTTI_BASE(DebugMenuPageBase)

    virtual ~DebugMenuPageBase();

    /// Makes the entry at `index` the selected one.
    void setCurrentItemIndex(s32 index);

    DebugMenuItemList& getItems() { return mItems; }

protected:
    // 0x08: not decompiled yet.
    u8 _8[0xf8];

    /// The entries on this page, in the order they are displayed.
    DebugMenuItemList mItems;  // 0x100
};
KSYS_CHECK_SIZE_NX150(DebugMenuPageBase, 0x118);

/// A debug menu page holding entries of type T.
template <typename T>
class DebugMenuPage : public DebugMenuPageBase {
public:
    T* addItem(s32 index, s32 value, const SafeStringBase<char>& name, s32 arg);
};

}  // namespace sead
