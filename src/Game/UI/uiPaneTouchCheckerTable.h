#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

class PaneTouchChecker;
class ScreenEx;

/// Owns the pane touch checkers of a screen.
class PaneTouchCheckerTable {
public:
    PaneTouchCheckerTable();
    virtual ~PaneTouchCheckerTable();

    PaneTouchChecker* getChecker(s32 index) const;

private:
    sead::Heap* mHeap;             // 0x08
    ScreenEx* mScreen;             // 0x10
    const void* mPaneData;         // 0x18
    s32 mNumCheckers;              // 0x20
    PaneTouchChecker** mCheckers;  // 0x28
    bool mUpdateEnabled;           // 0x30
};
KSYS_CHECK_SIZE_NX150(PaneTouchCheckerTable, 0x38);

}  // namespace uking::ui
