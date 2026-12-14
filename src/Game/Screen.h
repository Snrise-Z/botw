#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// A graphics-linked object that is registered with the graphics manager while a rune is active.
/// Shared with RuneMgr.
class Screen {
public:
    Screen();

    // These fields describe the screen-space quad that the rune screen uses and are written by
    // the rune managers directly.
    /* 0x00 */ bool mRegistered = false;
    /* 0x08 */ Screen* mNext = nullptr;
    /* 0x10 */ f32 mMinX = 3.4028235e38f;
    /* 0x14 */ f32 mMinY = 3.4028235e38f;
    /* 0x18 */ f32 mMaxX = -3.4028235e38f;
    /* 0x1c */ f32 mMaxY = -3.4028235e38f;
    /* 0x20 */ sead::Vector3f mPos = sead::Vector3f::zero;
    /* 0x2c */ f32 _2c = 0.0f;
    /* 0x30 */ f32 _30 = 0.0f;
    /* 0x34 */ f32 mWidth = 0.0f;
    /* 0x38 */ f32 mHeight = 0.0f;
    /* 0x3c */ f32 _3c = 0.36f;
    /* 0x40 */ f32 _40 = 0.48f;
    /* 0x44 */ s32 mType = 0;
    /* 0x48 */ u32 _48 = 0;
    /* 0x4c */ u32 _4c = 0;
};
KSYS_CHECK_SIZE_NX150(Screen, 0x50);

}  // namespace uking
