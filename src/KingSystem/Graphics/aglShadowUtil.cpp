#include "KingSystem/Graphics/aglShadowUtil.h"

#include <common/aglDrawContext.h>
#include <gfx/seadCamera.h>
#include <gfx/seadGraphicsContext.h>
#include <utility/aglDevTools.h>

namespace agl::sdw::ShadowUtil {

void calcViewDir(sead::Vector3f* direction, sead::Matrix34f view) {
    direction->set(-view(2, 0), -view(2, 1), -view(2, 2));
    direction->normalize();
}

void calcViewPos(sead::Vector3f* position, sead::Matrix34f view) {
    // For an orthonormal view the camera position is -R^T t.
    position->set(-view(0, 0) * view(0, 3) - view(1, 0) * view(1, 3) - view(2, 0) * view(2, 3),
                  -view(0, 1) * view(0, 3) - view(1, 1) * view(1, 3) - view(2, 1) * view(2, 3),
                  -view(0, 2) * view(0, 3) - view(1, 2) * view(1, 3) - view(2, 2) * view(2, 3));
}

void calcViewMatrix(sead::Matrix34f* view, const sead::Vector3f& position,
                    const sead::Vector3f& direction, const sead::Vector3f& up) {
    sead::LookAtCamera camera;
    camera.setPos(position);
    camera.setAt(position + direction);
    camera.setUp(up);
    camera.normalizeUp();
    camera.updateViewMatrix();
    *view = camera.getMatrix();
}

void calcNearFar(f32* near, f32* far, const sead::Matrix44f& projection) {
    sead::Matrix44f inverse;
    inverse.setInverse(projection);
    const auto distance = [&](f32 depth) {
        return -(inverse(2, 2) * depth + inverse(2, 3)) / (inverse(3, 2) * depth + inverse(3, 3));
    };
    if (near)
        *near = distance(-1.0f);
    if (far)
        *far = distance(1.0f);
}

// NON_MATCHING: The view-projection rows and the per-corner divisions are scheduled differently.
void drawFrustum(DrawContext* context, const sead::Matrix34f& view,
                 const sead::Matrix44f& projection, const sead::Matrix34f& camera_view,
                 const sead::Matrix44f& camera_projection, const sead::Color4f& color) {
    sead::GraphicsContext graphics;
    graphics.apply(context);
    utl::DevTools::beginDrawImm(context, camera_view, camera_projection);

    sead::Matrix44f view_proj;
    view_proj.setMul(projection, view);

    // The second ring sits just inside the far clip plane.
    sead::Vector3f corners[] = {
        {-1, 1, -1},    {-1, -1, -1},    {1, -1, -1},    {1, 1, -1},
        {-1, 1, 0.99f}, {-1, -1, 0.99f}, {1, -1, 0.99f}, {1, 1, 0.99f},
    };
    sead::Matrix44f inverse;
    inverse.setInverse(view_proj);
    for (s32 i = 0; i < 8; ++i) {
        auto& corner = corners[i];
        const f32 w = inverse(3, 0) * corner.x + inverse(3, 1) * corner.y +
                      inverse(3, 2) * corner.z + inverse(3, 3);
        const auto unproject = [&](s32 row) {
            return corner.x * (inverse(row, 0) / w) + corner.y * (inverse(row, 1) / w) +
                   corner.z * (inverse(row, 2) / w) + inverse(row, 3) / w;
        };
        corner.set(unproject(0), unproject(1), unproject(2));
    }

    for (s32 i = 0; i < 4; ++i) {
        const s32 next = (i + 1) % 4;
        utl::DevTools::drawLineImm(context, corners[i], corners[i + 4], color, 1.0f);
        utl::DevTools::drawLineImm(context, corners[i], corners[next], sead::Color4f::cGreen, 1.0f);
        utl::DevTools::drawLineImm(context, corners[i + 4], corners[next + 4], color, 1.0f);
    }
}

}  // namespace agl::sdw::ShadowUtil
