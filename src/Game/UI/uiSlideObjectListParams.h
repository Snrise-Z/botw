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

    s32 _270;        // 0x270
    s32 mItemCount;  // 0x274
    s32 _278;        // 0x278
    s32 _27c;        // 0x27c

    sead::Vector2f mPartsSize;  // 0x280

    f32 _288;  // 0x288
    f32 _28c;  // 0x28c
    f32 _290;  // 0x290
    f32 _294;  // 0x294
    f32 _298;  // 0x298
    f32 _29c;  // 0x29c

    bool _2a0;  // 0x2a0
    bool _2a1;  // 0x2a1
    bool _2a2;  // 0x2a2
    bool _2a3;  // 0x2a3
    bool _2a4;  // 0x2a4
    bool _2a5;  // 0x2a5

    u64 _2a8;  // 0x2a8
};
KSYS_CHECK_SIZE_NX150(SlideObjectListParams, 0x2b0);

}  // namespace uking::ui
