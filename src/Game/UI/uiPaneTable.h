#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The table of touch panes used by the touch checker. It owns the pane entries and is kept alive
/// by a sead singleton disposer.
class UiPaneTable {
    SEAD_SINGLETON_DISPOSER(UiPaneTable)
    UiPaneTable() = default;

public:
    virtual ~UiPaneTable();

private:
    s32 mCount = 0;             // 0x28
    void** mEntries = nullptr;  // 0x30
};
KSYS_CHECK_SIZE_NX150(UiPaneTable, 0x38);

}  // namespace uking::ui
