#pragma once

#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>

namespace sead {
class DrawContext;
}  // namespace sead

namespace aal {

struct Curve3DDrawArg;
class CustomCurve;

/// Draws the 3D debug graph of a custom curve in screen space or world space.
class CustomCurve3DDraw {
public:
    static void drawScreenSpaceGraph(const CustomCurve& curve, sead::DrawContext* context,
                                     const sead::Camera& camera, const sead::Projection& projection,
                                     const sead::Viewport& viewport, const Curve3DDrawArg* arg);
    static void draw3DGraph(const CustomCurve& curve, sead::DrawContext* context,
                            const sead::Camera& camera, const sead::Projection& projection,
                            const sead::Viewport& viewport, const Curve3DDrawArg* arg);
};

}  // namespace aal
