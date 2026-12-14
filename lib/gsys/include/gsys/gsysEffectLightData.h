#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <math/seadVector.h>

namespace gsys {

/// One light placement of the effect manager. Depending on mFlags the placement describes a point
/// light, a spot light or a masked spot light.
struct EffectLightData {
    enum Flag {
        Flag_Spot = 1 << 1,
        Flag_Masked = 1 << 2,
    };

    /* 0x00 */ sead::Color4f mDiffuseColor = sead::Color4f(0.0f, 0.0f, 0.0f, 1.0f);
    /* 0x10 */ sead::Color4f mSpecularColor = sead::Color4f(0.0f, 0.0f, 0.0f, 1.0f);
    /* 0x20 */ sead::Vector3f mPosition;
    /* 0x2c */ f32 mRadius;
    /* 0x30 */ f32 mDamp;
    /* 0x34 */ f32 mSpecularSize;
    /* 0x38 */ f32 _38;
    /* 0x3c */ u32 mFlags = 0;
    /* 0x40 */ u32 mVisibility;
    /* 0x44 */ sead::Vector3f mDirection;
    /* 0x50 */ f32 mAngle;
    /* 0x54 */ f32 mAngleDamp;
};
static_assert(sizeof(EffectLightData) == 0x58, "EffectLightData size mismatch");

}  // namespace gsys
