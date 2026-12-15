#pragma once

#include <container/seadListImpl.h>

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
    sead::ListNode* nth(s32 index) const { return sead::ListImpl::nth(index); }
    void pushBack(sead::ListNode* node) { sead::ListImpl::pushBack(node); }
    void erase(sead::ListNode* node) { sead::ListImpl::erase(node); }
};

}  // namespace sead
