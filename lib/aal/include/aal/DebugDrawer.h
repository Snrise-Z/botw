#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadCamera.h>
#include <gfx/seadColor.h>
#include <gfx/seadPrimitiveRenderer.h>
#include <gfx/seadProjection.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class DrawContext;
class TextWriter;
}  // namespace sead

namespace aal {

/// Draws simple 2D primitives in screen space for the audio debug visualisations.
class DebugDrawer {
public:
    explicit DebugDrawer(sead::TextWriter* writer);

    void begin(sead::DrawContext* context);
    void end();

    void drawRect(const sead::Vector2f& pos, const sead::Vector2f& size, const sead::Color4f& color,
                  bool draw_border, const sead::Color4f& border_color);
    void drawLine(const sead::Vector2f& from, const sead::Vector2f& to, const sead::Color4f& color);
    void drawFilledCircle(const sead::Vector2f& center, f32 radius, const sead::Color4f& color);

private:
    sead::PrimitiveDrawer mDrawer;      // 0x00
    sead::OrthoProjection mProjection;  // 0x28
    sead::LookAtCamera mCamera;         // 0xd8
};
KSYS_CHECK_SIZE_NX150(DebugDrawer, 0x138);

}  // namespace aal
