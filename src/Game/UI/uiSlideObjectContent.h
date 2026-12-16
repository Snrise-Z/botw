#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {
class AnimButton;
class BoxCursorNode;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

class ScreenEx;
class SlideObject;
class SlideObjectPage;

/// A focusable content of a slide page.
class SlideObjectContent {
public:
    SEAD_RTTI_BASE(SlideObjectContent)
    SlideObjectContent();
    virtual ~SlideObjectContent();

    virtual void init(sead::Heap* heap) {}
    virtual void finalize() {}
    virtual void update() {}
    virtual void refresh() {}
    virtual void releaseContent() {}
    virtual void onOpenStart() {}
    virtual void onOpenEnd() {}
    virtual void onCloseStart() {}
    virtual void onCloseEnd() {}
    virtual void onEnterView() {}
    virtual void onLeaveView() {}
    virtual void onButtonOnStart() {}
    virtual void onButtonOnEndMaybe() {}
    virtual void onButtonOffStartMaybe() {}
    virtual void onButtonOffEndMaybe() {}
    virtual void onButtonDownStart() {}
    virtual void onButtonDownEndMaybe() {}
    virtual void onButtonCancelStartMaybe() {}
    virtual void onButtonCancelEndMaybe() {}

    ScreenEx* getScreen();
    s32 getListIndex();
    s32 getIndexInList();
    /// @return whether the slide cursor is currently on this content.
    bool isCursorOn();

    eui::LayoutEx* mLayout;  // 0x08
    /// The button that the content's widgets are built from; it is turned on and off while the
    /// cursor is on the content.
    eui::AnimButton* mButton;  // 0x10

    SlideObjectPage* mPage;     // 0x18
    SlideObject* mSlideObject;  // 0x20

    eui::BoxCursorNode* mCursorNode;  // 0x28

    u32 mFlags;  // 0x30

    u8 _34[0x14];  // 0x34
};
KSYS_CHECK_SIZE_NX150(SlideObjectContent, 0x48);

}  // namespace uking::ui
