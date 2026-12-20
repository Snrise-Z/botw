#include "Game/UI/uiPaneTable.h"

#include <heap/seadHeap.h>

#include "KingSystem/System/UI/euiButtonBase.h"

namespace uking::ui {

SEAD_SINGLETON_DISPOSER_IMPL(UiPaneTable)

UiPaneTable::~UiPaneTable() {
    if (mEntries.getBufferPtr())
        mEntries.fill(nullptr);

    mEntries.freeBuffer();
}

// NON_MATCHING: codegen only. The compiler keeps the buffer member's address in a register and
// lays the null-check and zero-fill loop out differently (the same stores in the same order);
// only register allocation and block layout differ.
void UiPaneTable::alloc(sead::Heap* heap) {
    mEntries.tryAllocBuffer(145, heap);
    for (s32 i = 0, n = mEntries.size(); i < n; ++i)
        mEntries[i] = nullptr;
}

void UiPaneTable::setEntry(s32 index, eui::ButtonBase* entry) {
    if (mEntries.getBufferPtr() && mEntries.isIndexValid(index))
        mEntries[index] = entry;
}

void UiPaneTable::setEntriesActive(const sead::Buffer<s32>& indices, bool active) {
    for (s32 index : indices) {
        if (!mEntries.getBufferPtr())
            continue;
        if (!mEntries.isIndexValid(index))
            continue;

        eui::ButtonBase* entry = mEntries[index];
        if (!entry)
            continue;

        entry->SetActive(active);
    }
}

}  // namespace uking::ui
