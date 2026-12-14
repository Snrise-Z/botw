#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Layout parameters for a SlideObjectList (nested inside SlideObjectList at 0x28).
class SlideObjectListParams {
public:
    SlideObjectListParams();
    ~SlideObjectListParams();

    void copy(const SlideObjectListParams& other);

    sead::FixedSafeString<64> mName;  // 0x00
    sead::FixedSafeString<64> mStr1;  // 0x58
    sead::FixedSafeString<64> mStr2;  // 0xb0
    sead::FixedSafeString<64> mStr3;  // 0x108
    sead::FixedSafeString<64> mStr4;  // 0x160
    sead::FixedSafeString<64> mStr5;  // 0x1b8

    s32 mIconFrame;  // 0x210

    sead::FixedSafeString<64> mStr6;  // 0x218

    s32 mPageCount;       // 0x270
    s32 mItemCount;       // 0x274
    s32 mGroupItemCount;  // 0x278
    s32 mGroupsPerRow;    // 0x27c

    sead::Vector2f mPartsSize;  // 0x280

    sead::Vector2f mScrollRangeMargin;  // 0x288
    sead::Vector2f mOuterMargin;        // 0x290
    sead::Vector2f mInnerMargin;        // 0x298

    // Layout toggles configured by the individual screens. Their exact effect is not fully
    // known yet; the names describe the aspect of the layout they are expected to control.
    bool mIsVertical;         // 0x2a0
    bool mIsInfiniteScroll;   // 0x2a1
    bool mHasContentButtons;  // 0x2a2
    bool mHasPageNavi;        // 0x2a3
    bool mHasDebugDraw;       // 0x2a4
    bool mHasGuideParts;      // 0x2a5

    // Optional factory used by SlideObjectList::bindPageLayouts to create page layouts.
    void* mPageLayoutFactory;  // 0x2a8
};
KSYS_CHECK_SIZE_NX150(SlideObjectListParams, 0x2b0);

}  // namespace uking::ui
