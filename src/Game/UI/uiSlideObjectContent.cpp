#include "Game/UI/uiSlideObjectContent.h"

#include "Game/UI/uiSlideObject.h"

namespace uking::ui {

ScreenEx* SlideObjectContent::getScreen() {
    return mSlideObject->mScreen;
}

// NON_MATCHING: The original inlines getIndexInList and adds the preceding lists' total
// at the end. Here the accessor is out of line and its result starts the unsigned sum.
bool SlideObjectContent::isCursorOn() {
    // The cursor spans all lists, whereas the page index is local to the bound list.
    const auto& lists = mSlideObject->mLists;
    u32 index = 0;
    if (lists.isBufferReady()) {
        index = u32(getIndexInList());
        const s32 list_index = mPage->mList->mIndex;
        for (s32 i = 0; i < list_index; ++i) {
            if (const auto* list = lists[i])
                index += u32(list->mContentCount);
        }
    }
    return index == u32(mSlideObject->mCursorIndex);
}

}  // namespace uking::ui
