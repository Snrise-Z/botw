#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class SlideObject;
class SlideObjectPage;
}  // namespace uking::ui

namespace eui {
class BoxCursorNode;
}

namespace uking::ui {

/// A focusable content of a slide page.
class SlideObjectContent {
public:
    SEAD_RTTI_BASE(SlideObjectContent)
    virtual ~SlideObjectContent();

    u8 _08[0x10];  // 0x08

    SlideObjectPage* mPage;     // 0x18
    SlideObject* mSlideObject;  // 0x20

    eui::BoxCursorNode* mCursorNode;  // 0x28

    u32 mFlags;  // 0x30

    u8 _34[0x14];  // 0x34
};
KSYS_CHECK_SIZE_NX150(SlideObjectContent, 0x48);

}  // namespace uking::ui
