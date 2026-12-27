#pragma once

#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

namespace agl {
class DrawContext;
}

namespace agl::sdw::ShadowUtil {

void calcViewDir(sead::Vector3f* direction, sead::Matrix34f view);
void calcViewPos(sead::Vector3f* position, sead::Matrix34f view);
void calcViewMatrix(sead::Matrix34f* view, const sead::Vector3f& position,
                    const sead::Vector3f& direction, const sead::Vector3f& up);

void calcNearFar(f32* near, f32* far, const sead::Matrix44f& projection);
void drawFrustum(DrawContext* context, const sead::Matrix34f& view,
                 const sead::Matrix44f& projection, const sead::Matrix34f& camera_view,
                 const sead::Matrix44f& camera_projection, const sead::Color4f& color);

}  // namespace agl::sdw::ShadowUtil
