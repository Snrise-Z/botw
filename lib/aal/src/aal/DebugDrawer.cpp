#include "aal/DebugDrawer.h"

#include <gfx/seadTextWriter.h>
#include <gfx/seadViewport.h>

namespace aal {

void DebugDrawer::begin(sead::DrawContext* context) {
    mDrawer.setDrawContext(context);
    mDrawer.begin();
}

void DebugDrawer::end() {
    mDrawer.end();
}

void DebugDrawer::drawRect(const sead::Vector2f& pos, const sead::Vector2f& size,
                           const sead::Color4f& color, bool draw_border,
                           const sead::Color4f& border_color) {
    sead::Matrix34f* saved_mtx = mDrawer.getModelMatrix();

    sead::Matrix34f mtx;
    mtx.makeT(pos.x + size.x * 0.5f, -(pos.y + size.y * 0.5f), 0.0f);
    mtx.scaleBases(size.x, size.y, 0.0f);

    mDrawer.setModelMatrix(&mtx);
    mDrawer.drawQuad(color, color);
    if (draw_border)
        mDrawer.drawBox(border_color, border_color);
    mDrawer.setModelMatrix(saved_mtx);
}

void DebugDrawer::drawLine(const sead::Vector2f& from, const sead::Vector2f& to,
                           const sead::Color4f& color) {
    sead::Vector3f from3(from.x, -from.y, 0.0f);
    sead::Vector3f to3(to.x, -to.y, 0.0f);
    mDrawer.drawLine(from3, to3, color);
}

void DebugDrawer::drawFilledCircle(const sead::Vector2f& center, f32 radius,
                                   const sead::Color4f& color) {
    sead::Vector3f center3(center.x, -center.y, 0.0f);
    mDrawer.drawSphere4x8(center3, radius, color);
}

}  // namespace aal
