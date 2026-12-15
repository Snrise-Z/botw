#include "Game/UI/uiPaneTouchCheckerTable.h"

#include "Game/UI/uiPaneTouchChecker.h"

namespace uking::ui {

PaneTouchCheckerTable::PaneTouchCheckerTable()
    : mHeap(nullptr), mScreen(nullptr), mPaneData(nullptr), mNumCheckers(0), mCheckers(nullptr),
      mUpdateEnabled(true) {}

// NON_MATCHING: the loop counter decrement is scheduled after the slot-clearing store and the
// pointer increment is folded into that store; the iteration order, the deletions and all the
// nulling are identical.
PaneTouchCheckerTable::~PaneTouchCheckerTable() {
    const s32 count = mNumCheckers;
    PaneTouchChecker** checker = mCheckers;
    for (s32 i = 0; i < count; ++i, ++checker) {
        delete *checker;
        *checker = nullptr;
    }
    delete[] mCheckers;
    mCheckers = nullptr;
    mNumCheckers = 0;
}

PaneTouchChecker* PaneTouchCheckerTable::getChecker(s32 index) const {
    if (!mCheckers)
        return nullptr;
    if (u32(index) >= u32(mNumCheckers))
        return nullptr;
    return mCheckers[index];
}

}  // namespace uking::ui
