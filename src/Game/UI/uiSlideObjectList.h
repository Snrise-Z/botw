#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// One entry of a SlideObject's list array; represents a page of the slide.
class SlideObjectList {
public:
    virtual ~SlideObjectList();

    // Unknown members (the nested SlideObjectListParams lives at 0x28):
    u8 _08[0x294];  // 0x08

    s32 mContentCount;    // 0x29c
    s32 mGroupItemCount;  // 0x2a0
    s32 mGroupsPerRow;    // 0x2a4

    u8 _2a8[0x22];  // 0x2a8
    bool _2ca;      // 0x2ca

    u8 _2cb[0x25];  // 0x2cb

    s32 mIndex;     // 0x2f0
    s32 mRowCount;  // 0x2f4

    u8 _2f8[0x94];  // 0x2f8

    bool mHidden;    // 0x38c
    bool mDisabled;  // 0x38d

    u8 _38e[0x0a];  // 0x38e
};
KSYS_CHECK_SIZE_NX150(SlideObjectList, 0x398);

}  // namespace uking::ui
