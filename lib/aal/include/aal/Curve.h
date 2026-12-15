#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "aal/FixedNamedObj.h"

namespace sead {
class Camera;
class DrawContext;
class Projection;
class TextWriter;
class Viewport;
}  // namespace sead

namespace aal {

class Curve3DDrawArg;

/// Base class for the attenuation curves.
class Curve : public FixedNamedObj<32> {
    SEAD_RTTI_BASE(Curve)
public:
    /// Parameters of the debug graph shown for a curve.
    struct DrawGraphArg {
        /// The graph parameters that can be shared with AttenuationMgr.
        struct GraphParam {
            s32 sampleCount = 128;
            f32 markerRadius = 5.0f;
            sead::Color4f textColor{1.0f, 1.0f, 1.0f, 1.0f};
            sead::Color4f backgroundColor{0.1f, 0.1f, 0.1f, 0.5f};
            f32 markerDistance = 0.0f;
            f32 cullingDistance = 0.0f;
            f32 cullingMargin = 0.0f;
            bool drawBackground = true;
            bool drawCurve = true;
            bool drawText = true;
        };

        f32 range = 200.0f;
        f32 posX = 300.0f;
        f32 posY = 100.0f;
        f32 width = 800.0f;
        f32 height = 400.0f;
        f32 gridX = 10.0f;
        f32 gridY = 0.1f;
        GraphParam graph;
    };

    ~Curve() override {}

    virtual f32 interpolate(f32 param) const;
    virtual f32 getCullingStartDistance() const;
    virtual void drawGraph(sead::DrawContext* context, sead::TextWriter* writer,
                           const DrawGraphArg* arg) const;
    virtual void draw3DGraph(sead::DrawContext* context, const sead::Camera& camera,
                             const sead::Projection& projection, const sead::Viewport& viewport,
                             const Curve3DDrawArg* arg) const;
    virtual void saveToXmlDocument(bool flag);
    virtual void loadFromXmlDocument(const sead::SafeString& path);

private:
    u8 _50[0x18];  // 0x50
};
static_assert(sizeof(Curve) == 0x68, "aal::Curve size mismatch");
static_assert(sizeof(Curve::DrawGraphArg) == 0x54, "aal::Curve::DrawGraphArg size mismatch");

/// Parameters of the 3D debug graph drawn for a curve. Only the fields read by the decompiled
/// visualisers are modelled; the remaining original layout is not decompiled yet.
struct Curve3DDrawArg {
    sead::Vector3f posMin;    // 0x00
    sead::Vector3f posMax;    // 0x0c
    sead::Color4f color0;     // 0x18
    sead::Color4f color1;     // 0x28
    sead::Color4f color2;     // 0x38
    sead::Color4f color3;     // 0x48
    sead::Vector2f textPos0;  // 0x58
    sead::Vector2f textPos1;  // 0x60
    u8 _68[0x08];             // 0x68
    f32 distance0;            // 0x70
    f32 distance1;            // 0x74
    u8 _78[0x04];             // 0x78
    f32 unitDistance;         // 0x7c
    u8 _80[0x08];             // 0x80
    s32 sampleCount;          // 0x88
    u8 _8c[0x9c];             // 0x8c
    f32 screenPosX;           // 0x128
    f32 screenPosY;           // 0x12c
    u8 _130[0x04];            // 0x130
    f32 cullingDistance;      // 0x134
    f32 cullingMargin;        // 0x138
    u8 flags;                 // 0x13c
    u8 _13d[0x03];            // 0x13d
};

}  // namespace aal
