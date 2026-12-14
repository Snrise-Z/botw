#include "Game/UI/uiSlideObjectListParams.h"

#include <cfloat>

namespace uking::ui {

// Sentinel size applied to mPartsSize while it has not been configured yet.
static sead::Vector2f sInvalidPartsSize(FLT_MAX, FLT_MAX);

// NON_MATCHING: identical values and copy order; clang picks different callee-saved registers and
// merges adjacent scalar stores into wider ones differently than the original. The original also
// loads the default FLT_MAX / zero sentinels from a shared global vector object, while the
// equivalent scalar assignments here are materialised without that load.
SlideObjectListParams::SlideObjectListParams()
    : mIconFrame(0), mPageCount(0), mItemCount(-1), mGroupItemCount(-1), mGroupsPerRow(-1),
      mPartsSize(sInvalidPartsSize), mScrollRangeMargin(0.0f, 0.0f), mOuterMargin(0.0f, 0.0f),
      mInnerMargin(0.0f, 0.0f), mIsVertical(false), mIsInfiniteScroll(false),
      mHasContentButtons(false), mHasPageNavi(false), mHasDebugDraw(false), mHasGuideParts(false),
      mPageLayoutFactory(nullptr) {
    mName.clear();
    mStr1.clear();
    mStr2.clear();
    mStr3.format("N_PartsSize_00");
    mStr4.clear();
    mStr5.clear();
    mStr6.clear();

    mIconFrame = 0;
    mPageCount = 3;
    mItemCount = 0;
    mGroupItemCount = 1;
    mGroupsPerRow = 1;

    mPartsSize = sInvalidPartsSize;

    mScrollRangeMargin.set(0.0f, 0.0f);
    mOuterMargin.set(0.0f, 0.0f);
    mInnerMargin.set(0.0f, 0.0f);

    mIsVertical = false;
    mIsInfiniteScroll = false;
    mHasContentButtons = true;
    mHasPageNavi = true;
    mHasDebugDraw = false;
    mHasGuideParts = true;

    mPageLayoutFactory = nullptr;
}

// NON_MATCHING: same field resets as the constructor; only register allocation and the width of the
// merged scalar stores (and loading the FLT_MAX sentinel from a global instead of inline) differ.
SlideObjectListParams::~SlideObjectListParams() {
    mIconFrame = 0;
    mPageCount = 0;
    mItemCount = -1;
    mGroupItemCount = -1;
    mGroupsPerRow = -1;

    mPartsSize = sInvalidPartsSize;

    mScrollRangeMargin.set(0.0f, 0.0f);
    mOuterMargin.set(0.0f, 0.0f);
    mInnerMargin.set(0.0f, 0.0f);

    mIsVertical = false;
    mIsInfiniteScroll = false;
    mHasContentButtons = false;
    mHasPageNavi = false;
    mHasDebugDraw = false;
    mHasGuideParts = false;

    mPageLayoutFactory = nullptr;

    mName.clear();
    mStr1.clear();
    mStr2.clear();
    mStr3.clear();
    mStr4.clear();
    mStr5.clear();
    mStr6.clear();
}

// NON_MATCHING: every field is copied faithfully; clang emits the two-component mPartsSize copy as
// separate word-sized accesses instead of the original's single wide access.
void SlideObjectListParams::copy(const SlideObjectListParams& other) {
    mName = other.mName;
    mStr1 = other.mStr1;
    mStr2 = other.mStr2;
    mStr3 = other.mStr3;
    mStr4 = other.mStr4;
    mStr5 = other.mStr5;
    mIconFrame = other.mIconFrame;
    mStr6 = other.mStr6;
    mPageCount = other.mPageCount;
    mItemCount = other.mItemCount;
    mGroupItemCount = other.mGroupItemCount;
    mGroupsPerRow = other.mGroupsPerRow;
    mPartsSize = other.mPartsSize;
    mScrollRangeMargin = other.mScrollRangeMargin;
    mOuterMargin = other.mOuterMargin;
    mInnerMargin = other.mInnerMargin;
    mIsVertical = other.mIsVertical;
    mIsInfiniteScroll = other.mIsInfiniteScroll;
    mHasContentButtons = other.mHasContentButtons;
    mHasPageNavi = other.mHasPageNavi;
    mHasDebugDraw = other.mHasDebugDraw;
    mHasGuideParts = other.mHasGuideParts;
    mPageLayoutFactory = other.mPageLayoutFactory;
}

}  // namespace uking::ui
