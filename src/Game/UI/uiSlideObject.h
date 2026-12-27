#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiSlideObjectContent.h"
#include "Game/UI/uiSlideObjectList.h"
#include "Game/UI/uiSlideObjectPage.h"
#include "Game/UI/uiSlideObjectParams.h"
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Screen;
}

namespace uking::ui {

/// A scrollable list control (used by the pause menu, album, etc.).
class SlideObject : public eui::ControlBase {
public:
    NN_RUNTIME_TYPEINFO(eui::ControlBase)

    /// A slide event and its callback, both stored by the screen that owns the list.
    struct SlideSound {
        sead::Delegate1<eui::Screen, const char*> mCallback;
        sead::FixedSafeString<128> mEventName;
    };
    KSYS_CHECK_SIZE_NX150(SlideSound, 0xb8);

    SlideObject();
    virtual ~SlideObject();

    void Update(f32 step) override;
    virtual void onSetupLayout(bool immediate);
    virtual void onSetupLayout2(bool immediate);
    virtual void onPostUpdate();
    virtual void onRefreshContents();
    virtual void onReleaseContents();
    virtual void onCursorSettled();
    virtual void onOpenStart();
    virtual void onOpenEnd();
    virtual void onCloseStart();
    virtual void onCloseEnd();

    bool isOpened() const;

    void requestOpen(s32 state);
    void requestClose(s32 state);
    void setActive(bool active);

    bool setPage(s32 row, s32 page, s32 mode);
    void moveCursorKeepRowColMaybe(s32 row, s32 page, s32 mode);
    void clampRowColInPage(s32* a, s32* b, s32 page, s32 row);
    void calcIndexInAllFromRowCol(s32 page, s32 row, s32 a, s32 b, s32* out);
    void selectPageByIndexInAll(s32 index, s32 mode);
    void selectPageInList(s32 offset, s32 listIndex, s32 mode);
    void selectNextPage(s32 mode);
    void selectPrevPage(s32 mode);
    bool focusContentByIndexInAll(s32 index);
    void focusContentInList(s32 offset, u32 listIndex);

private:
    friend class ShortCutList;
    friend class SlideObjectContent;

    void calcPagePos(s32 row, s32 page, sead::Vector2f* pos);
    void applyScroll(bool reset);
    SlideObjectContent* getContentByIndexInAll(s32 index);
    void indexToRowCol(SlideObjectList* list, s32 index, s32* row, s32* col);

    u64 _28;  // 0x28
    u64 _30;  // 0x30
    u64 _38;  // 0x38
    u64 _40;  // 0x40
    u64 _48;  // 0x48
    u64 _50;  // 0x50
    u64 _58;  // 0x58

    ScreenEx* mScreen;  // 0x60

    SlideObjectParams mParams;  // 0x68

    sead::PtrArray<SlideObjectList> mLists;       // 0x288
    sead::PtrArray<SlideObjectPage> mPageGroups;  // 0x298

    s32 mNumLists;  // 0x2a8
    s32 _2ac;       // 0x2ac

    f32 _2b0;  // 0x2b0
    f32 _2b4;  // 0x2b4
    f32 _2b8;  // 0x2b8
    f32 _2bc;  // 0x2bc
    f32 _2c0;  // 0x2c0
    f32 _2c4;  // 0x2c4
    f32 _2c8;  // 0x2c8
    f32 _2cc;  // 0x2cc

    sead::Vector2f mPagePos;  // 0x2d0

    /// The cursor's position across the lists, distinct from the target selection.
    s32 mCursorIndex;  // 0x2d8

    s32 mIndexInAll;  // 0x2dc
    s32 _2e0;         // 0x2e0
    s32 _2e4;         // 0x2e4
    s32 mPageIndex;   // 0x2e8
    s32 _2ec;         // 0x2ec
    s32 mRow;         // 0x2f0
    s32 _2f4;         // 0x2f4
    s32 _2f8;         // 0x2f8

    f32 _2fc;  // 0x2fc

    u8 _300[0x0c];  // 0x300

    s32 mPrevFocusIndex;  // 0x30c
    s32 mFocusIndex;      // 0x310

    u8 _314[0x0c];  // 0x314
    s32 _320;       // 0x320
    u8 _324[0x0c];  // 0x324
    s32 _330;       // 0x330
    s32 _334;       // 0x334
    s32 mMode;      // 0x338

    s32 mRequestOpenState;  // 0x33c
    s32 mOpenState;         // 0x340

    u8 _344[0x04];  // 0x344

    sead::FixedSafeString<64> mName;  // 0x348

    u8 _3a0[0x28];  // 0x3a0
};
KSYS_CHECK_SIZE_NX150(SlideObject, 0x3c8);

}  // namespace uking::ui
