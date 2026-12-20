#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {
class ButtonBase;
}  // namespace eui

namespace uking::ui {

/// The table of buttons that the touch checker and the screens use to register the panes of a
/// layout. It owns the buttons and is kept alive by a sead singleton disposer.
class UiPaneTable {
    SEAD_SINGLETON_DISPOSER(UiPaneTable)
    UiPaneTable() = default;

public:
    virtual ~UiPaneTable();

    /// Allocates the entry table on @a heap and clears it.
    void alloc(sead::Heap* heap);

    /// Stores @a entry in the table at @a index if the index is valid.
    void setEntry(s32 index, eui::ButtonBase* entry);

    /// Calls SetActive(@a active) on the buttons at every index of @a indices.
    void setEntriesActive(const sead::Buffer<s32>& indices, bool active);

private:
    sead::Buffer<eui::ButtonBase*> mEntries;  // 0x28
};
KSYS_CHECK_SIZE_NX150(UiPaneTable, 0x38);

}  // namespace uking::ui
