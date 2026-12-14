#include "aal/DebugDrawer.h"

namespace aal {

void DebugDrawer::begin(sead::DrawContext* context) {
    setDrawContext(context);
    sead::PrimitiveDrawer::begin();
}

void DebugDrawer::end() {
    sead::PrimitiveDrawer::end();
}

void DebugDrawer::drawLine(const sead::Vector2f& from, const sead::Vector2f& to,
                           const sead::Color4f& color) {
    sead::Vector3f from3(from.x, -from.y, 0.0f);
    sead::Vector3f to3(to.x, -to.y, 0.0f);
    sead::PrimitiveDrawer::drawLine(from3, to3, color);
}

void DebugDrawer::drawFilledCircle(const sead::Vector2f& center, f32 radius,
                                   const sead::Color4f& color) {
    sead::Vector3f center3(center.x, -center.y, 0.0f);
    sead::PrimitiveDrawer::drawSphere4x8(center3, radius, color);
}

}  // namespace aal
