#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace aal {

/// Parameters of the 3D debug graph drawn for a curve. Only the fields read by the decompiled
/// visualisers are modelled; the remaining original layout is not decompiled yet.
struct Curve3DDrawArg {
    sead::Vector3f posMin;            // 0x00
    sead::Vector3f posMax;            // 0x0c
    sead::Color4f color0;             // 0x18
    sead::Color4f color1;             // 0x28
    sead::Color4f color2;             // 0x38
    sead::Color4f color3;             // 0x48
    sead::Color4f textColor;          // 0x58
    u8 _68[0x08];                     // 0x68
    f32 markerDistanceRatio;          // 0x70
    f32 markerValueRatio;             // 0x74
    u8 _78[0x04];                     // 0x78
    f32 unitDistance;                 // 0x7c
    u8 _80[0x08];                     // 0x80
    s32 sampleCount;                  // 0x88
    u8 _8c[0x04];                     // 0x8c
    sead::FixedSafeString<128> name;  // 0x90
    f32 graphSizeY;                   // 0x128
    f32 graphSizeX;                   // 0x12c
    u8 _130[0x04];                    // 0x130
    f32 cullingDistance;              // 0x134
    f32 cullingMargin;                // 0x138
    u8 flags;                         // 0x13c
    u8 _13d[0x03];                    // 0x13d
};
static_assert(sizeof(Curve3DDrawArg) == 0x140, "aal::Curve3DDrawArg size mismatch");

}  // namespace aal
