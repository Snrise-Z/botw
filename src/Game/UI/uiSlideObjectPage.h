#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class SlideObjectList;

/// A page of a slide list. Declared here only for the members that
/// uking::ui::SlideObject uses; the implementation is not decompiled yet.
class SlideObjectPage {
public:
    SEAD_RTTI_BASE(SlideObjectPage)
    virtual ~SlideObjectPage();

    u8 _08[0x08];  // 0x08

    SlideObjectList* mList;  // 0x10

    u8 _18[0x30];  // 0x18
};
KSYS_CHECK_SIZE_NX150(SlideObjectPage, 0x48);

}  // namespace uking::ui
