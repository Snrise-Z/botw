#pragma once

#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>

namespace sead {
class DrawContext;
}  // namespace sead

namespace aal {

struct Curve3DDrawArg;
class RollOffCurve;

/// Draws the 3D debug graph of a roll-off curve in screen space or world space.
class RollOffCurve3DDraw {
public:
    static void drawScreenSpaceGraph(const RollOffCurve& curve, sead::DrawContext* context,
                                     const sead::Camera& camera, const sead::Projection& projection,
                                     const sead::Viewport& viewport, const Curve3DDrawArg* arg);
    static void draw3DGraph(const RollOffCurve& curve, sead::DrawContext* context,
                            const sead::Camera& camera, const sead::Projection& projection,
                            const sead::Viewport& viewport, const Curve3DDrawArg* arg);
};

}  // namespace aal
