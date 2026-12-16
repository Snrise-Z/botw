#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <hostio/seadHostIONode.h>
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

struct Curve3DDrawArg;

/// Base class for the attenuation curves.
class Curve : public FixedNamedObj<32>, public sead::hostio::Node {
    SEAD_RTTI_BASE(Curve)
public:
    Curve() {}
    explicit Curve(const sead::SafeString& name) { FixedNamedObj<32>::setObjName(name); }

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

    virtual f32 interpolate(f32 param) const = 0;
    virtual f32 getCullingStartDistance() const;
    virtual void drawGraph(sead::DrawContext* context, sead::TextWriter* writer,
                           const DrawGraphArg* arg) const;
    virtual void draw3DGraph(sead::DrawContext* context, const sead::Camera& camera,
                             const sead::Projection& projection, const sead::Viewport& viewport,
                             const Curve3DDrawArg* arg) const;
    virtual void saveToXmlDocument(bool flag);
    virtual void loadFromXmlDocument(const sead::SafeString& path);

private:
    u8 _58[0x10] = {};  // 0x58
};
static_assert(sizeof(Curve) == 0x68, "aal::Curve size mismatch");
static_assert(sizeof(Curve::DrawGraphArg) == 0x54, "aal::Curve::DrawGraphArg size mismatch");

}  // namespace aal
