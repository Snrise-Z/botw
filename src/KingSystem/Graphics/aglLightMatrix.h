#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace agl::sdw {

/// The view and projection matrix of the light a depth shadow is cast by.
class LightMatrix {
public:
    LightMatrix();

    /// Builds the light matrices from a light direction; the light is directional.
    void update(const sead::Vector3f& light_dir);
    /// Sets the light matrices to the given view and projection matrices; the light is not
    /// directional.
    void update(const sead::Matrix34f& view, const sead::Matrix44f& proj);

    /// Calculates the light-space view and projection matrices of the camera's view frustum.
    void calcLightSpace(sead::Matrix34f* light_space_view, sead::Matrix44f* light_space_proj,
                        const sead::Matrix34f& cam_view) const;
    void calcLightSpace(sead::Matrix34f* light_space_view, sead::Matrix44f* light_space_proj,
                        const sead::Vector3f& light_dir) const;

    /// The light's view matrix.
    sead::Matrix34f mViewMatrix;  // 0x00
    /// The light's projection matrix.
    sead::Matrix44f mProjectionMatrix;  // 0x30
    /// True when the light is directional, i.e. its matrices are built from a light direction.
    bool mIsDirectional;  // 0x70
};
KSYS_CHECK_SIZE_NX150(LightMatrix, 0x74);

}  // namespace agl::sdw
