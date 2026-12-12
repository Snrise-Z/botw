#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Layout parameters for a SlideObject.
class SlideObjectParams {
public:
    SlideObjectParams();
    ~SlideObjectParams();

    sead::FixedSafeString<64> mName;  // 0x00

    s32 mIndex;       // 0x58
    s32 _5c;          // 0x5c
    s32 mState;       // 0x60
    s32 mLayoutType;  // 0x64
    s32 mLayoutDir;   // 0x68

    f32 _6c;  // 0x6c
    f32 _70;  // 0x70
    f32 _74;  // 0x74
    f32 _78;  // 0x78
    f32 _7c;  // 0x7c
    f32 _80;  // 0x80
    f32 _84;  // 0x84
    f32 _88;  // 0x88
    f32 _8c;  // 0x8c
    f32 _90;  // 0x90
    f32 _94;  // 0x94
    f32 _98;  // 0x98
    f32 _9c;  // 0x9c
    f32 _a0;  // 0xa0
    f32 _a4;  // 0xa4
    f32 _a8;  // 0xa8

    sead::FixedSafeString<64> mStr1;  // 0xb0
    sead::FixedSafeString<64> mStr2;  // 0x108
    sead::FixedSafeString<64> mStr3;  // 0x160
    sead::FixedSafeString<64> mStr4;  // 0x1b8

    bool _210;  // 0x210
    s32 _214;   // 0x214
    bool _218;  // 0x218
};
KSYS_CHECK_SIZE_NX150(SlideObjectParams, 0x220);

inline SlideObjectParams::~SlideObjectParams() {
    mName.clear();
    mIndex = -1;
    _5c = 0;
    mState = -1;
    mLayoutType = -1;
    mLayoutDir = -1;
    _6c = 0;
    _70 = 0;
    _74 = 0;
    _78 = 0;
    _7c = 0;
    _80 = 0;
    _84 = 0;
    _88 = 0;
    _8c = 0;
    _90 = 0;
    _94 = 0;
    _98 = 0;
    _9c = 0;
    _a0 = 0;
    _a4 = 0;
    _a8 = 0;
    mStr1.clear();
    mStr2.clear();
    mStr3.clear();
    mStr4.clear();
    _210 = false;
    _214 = 0x1e;
    _218 = false;
}

}  // namespace uking::ui
