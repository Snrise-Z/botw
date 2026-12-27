#include "KingSystem/Graphics/aglLightMatrix.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/Graphics/aglShadowUtil.h"

namespace agl::sdw {

namespace {

sead::Vector3f getViewDir(const sead::Matrix34f& view) {
    sead::Vector3f direction;
    ShadowUtil::calcViewDir(&direction, view);
    return direction;
}

sead::Vector3f getViewPos(const sead::Matrix34f& view) {
    sead::Vector3f position;
    ShadowUtil::calcViewPos(&position, view);
    return position;
}

void calcDirectionalView(sead::Matrix34f* view, const sead::Matrix34f& light_view,
                         const sead::Vector3f& up) {
    const auto direction = getViewDir(light_view);
    const auto position = getViewPos(light_view);
    ShadowUtil::calcViewMatrix(view, position, direction, up);
}

}  // namespace

LightMatrix::LightMatrix() : mIsDirectional(true) {
    update(-sead::Vector3f::ey);
}

// NON_MATCHING: Direction X and Y use swapped registers and the projection stores pair differently.
void LightMatrix::update(const sead::Vector3f& light_dir) {
    auto direction = light_dir;
    direction.normalize();
    auto up = direction.cross(sead::Vector3f::ex);
    const f32 epsilon = sead::Mathf::epsilon();
    if (up.normalize() < epsilon || sead::Mathf::abs(direction.dot(up)) > 1.0f - epsilon)
        up.setCross(direction, sead::Vector3f::ez);

    ShadowUtil::calcViewMatrix(&mViewMatrix, sead::Vector3f::zero, light_dir, up);
    sead::Matrix44CalcCommon<f32>::makeIdentity(mProjectionMatrix);
    mProjectionMatrix(2, 2) = -1.0f;
    mIsDirectional = true;
}

void LightMatrix::update(const sead::Matrix34f& view, const sead::Matrix44f& proj) {
    mViewMatrix = view;
    mProjectionMatrix = proj;
    mIsDirectional = false;
}

// NON_MATCHING: The camera up vector and light direction occupy opposite stack slots.
void LightMatrix::calcLightSpace(sead::Matrix34f* light_space_view,
                                 sead::Matrix44f* light_space_proj,
                                 const sead::Matrix34f& cam_view) const {
    if (light_space_view) {
        if (mIsDirectional) {
            const auto up = getViewDir(cam_view);
            calcDirectionalView(light_space_view, mViewMatrix, up);
        } else {
            *light_space_view = mViewMatrix;
        }
    }
    if (light_space_proj)
        *light_space_proj = mProjectionMatrix;
}

void LightMatrix::calcLightSpace(sead::Matrix34f* light_space_view,
                                 sead::Matrix44f* light_space_proj,
                                 const sead::Vector3f& up) const {
    if (light_space_view) {
        if (mIsDirectional)
            calcDirectionalView(light_space_view, mViewMatrix, up);
        else
            *light_space_view = mViewMatrix;
    }
    if (light_space_proj)
        *light_space_proj = mProjectionMatrix;
}

}  // namespace agl::sdw
