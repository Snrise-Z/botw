#pragma once

#include <basis/seadNew.h>
#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include <debug/seadDebugMenuPageBase.h>
#include "KingSystem/Utils/seadDebugMenuItemBase.h"
#include "KingSystem/Utils/seadDebugMenuItemList.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

class Heap;

/// A debug menu page that owns a pool of entries of type T.
template <typename T>
class DebugMenuPage : public DebugMenuPageBase {
    SEAD_RTTI_OVERRIDE(DebugMenuPage<T>, DebugMenuPageBase)

public:
    DebugMenuPage(s32 pageType, s32 itemNum, const SafeStringBase<char>& name, Heap* heap);

    ~DebugMenuPage() override;

    /// Adds an entry to the page and returns it. The entry is taken from the page's item pool.
    T* addItem(s32 index, s32 value, const SafeStringBase<char>& name, s32 level);

    DebugMenuItemList& getItems() { return mItems; }

    /// Name of the page, shown as the title.
    const SafeStringBase<char>& getName() const { return mName; }

    /// Identifier used by the entries that open this page.
    s32 getPageType() const { return mPageType; }

    /// Entry that is currently selected on the page.
    DebugMenuItemBase* getCurrentItem() const { return mCurrentItem; }

protected:
    s32 getItemSize_() const override;
    T* getNthItem_(s32 index) override;
    s32 getIndexOf_(DebugMenuItemBase* item) override;
    T* getNextItem_(DebugMenuItemBase* item) override;
    T* getParentItem_(DebugMenuItemBase* item) override;

private:
    /// The entries on this page, in the order they are displayed.
    DebugMenuItemList mItems;  // 0x100

    /// Head of the singly linked list of unused entries.
    T* mFreeItem;  // 0x118

    /// Raw storage for all entries of the page.
    u8* mItemPool;  // 0x120

    /// Number of entries in the pool, i.e. the maximum number of entries of the page.
    s32 mItemNum;  // 0x128
};

template <typename T>
DebugMenuPage<T>::DebugMenuPage(s32 pageType, s32 itemNum, const SafeStringBase<char>& name,
                                Heap* heap)
    : DebugMenuPageBase(pageType, name), mFreeItem(nullptr), mItemPool(nullptr), mItemNum(0) {
    if (itemNum < 1)
        return;

    // The pool holds raw storage; the entries are only constructed when they are used so that
    // unused entries do not have to be destroyed.
    mItemPool = new (heap, static_cast<s32>(alignof(T)), std::nothrow) u8[sizeof(T) * itemNum];
    if (!mItemPool)
        return;

    mFreeItem = reinterpret_cast<T*>(mItemPool);
    for (s32 i = 0; i < itemNum - 1; ++i)
        *reinterpret_cast<T**>(mItemPool + i * sizeof(T)) =
            reinterpret_cast<T*>(mItemPool + (i + 1) * sizeof(T));
    *reinterpret_cast<T**>(mItemPool + (itemNum - 1) * sizeof(T)) = nullptr;
    mItemNum = itemNum;
}

// NON_MATCHING: the end-of-list sentinel and the address of the free-list head are kept in
// different registers and the prologue is laid out differently. Only register allocation and
// scheduling differ.
template <typename T>
DebugMenuPage<T>::~DebugMenuPage() {
    if (!mItemPool)
        return;

    // Destroy every entry and link it back into the free list.
    ListNode* node = mItems.first();
    while (node != mItems.end()) {
        ListNode* next = node->next();
        mItems.erase(node);

        T* item = reinterpret_cast<T*>(PtrUtil::addOffset(node, -sizeof(DebugMenuItemBase)));
        item->~T();
        *reinterpret_cast<T**>(item) = mFreeItem;
        mFreeItem = item;

        node = next;
    }

    delete[] mItemPool;
    mItemNum = 0;
    mFreeItem = nullptr;
    mItemPool = nullptr;
}

// NON_MATCHING: the two stores that clear the new entry's list node are emitted in the opposite
// order and one of them uses a pre-indexed address. Only instruction selection and scheduling
// differ.
template <typename T>
T* DebugMenuPage<T>::addItem(s32 index, s32 value, const SafeStringBase<char>& name, s32 level) {
    T* item = nullptr;
    if (mItems.size() < mItemNum) {
        item = mFreeItem;
        if (item)
            mFreeItem = *reinterpret_cast<T**>(item);

        new (item) T();
        ListNode* node =
            reinterpret_cast<ListNode*>(PtrUtil::addOffset(item, sizeof(DebugMenuItemBase)));
        node->init_();
        mItems.pushBack(node);
    }

    item->mIndex = index;
    item->mValue = value;
    item->mName.copy(name);
    item->mLevel = level;
    return item;
}

template <typename T>
s32 DebugMenuPage<T>::getItemSize_() const {
    return mItems.size();
}

template <typename T>
T* DebugMenuPage<T>::getNthItem_(s32 index) {
    ListNode* node = mItems.nth(index);
    return node ? static_cast<T*>(node) : nullptr;
}

template <typename T>
s32 DebugMenuPage<T>::getIndexOf_(DebugMenuItemBase* item) {
    // The list node is stored right after the DebugMenuItemBase subobject.
    return mItems.indexOf(
        reinterpret_cast<ListNode*>(PtrUtil::addOffset(item, sizeof(DebugMenuItemBase))));
}

template <typename T>
T* DebugMenuPage<T>::getNextItem_(DebugMenuItemBase* item) {
    ListNode* node =
        reinterpret_cast<ListNode*>(PtrUtil::addOffset(item, sizeof(DebugMenuItemBase)))->next();
    if (node == mItems.end())
        return nullptr;
    return reinterpret_cast<T*>(PtrUtil::addOffset(node, -sizeof(DebugMenuItemBase)));
}

template <typename T>
T* DebugMenuPage<T>::getParentItem_(DebugMenuItemBase* item) {
    const s8 level = static_cast<T*>(item)->mLevel;
    if (level < 1)
        return nullptr;

    T* current = static_cast<T*>(item);
    while (true) {
        ListNode* prev =
            reinterpret_cast<ListNode*>(PtrUtil::addOffset(current, sizeof(DebugMenuItemBase)))
                ->prev();
        T* parent = reinterpret_cast<T*>(PtrUtil::addOffset(prev, -sizeof(DebugMenuItemBase)));
        if (prev == mItems.end())
            parent = nullptr;
        if (parent && parent->mLevel >= level) {
            current = parent;
            continue;
        }
        return parent;
    }
}

}  // namespace sead
