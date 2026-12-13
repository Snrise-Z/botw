#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <math/seadVector.h>

namespace agl::lght {

class LightPrePass {
public:
    class Context;
    class CallbackArg;

    void setSpotLight(s32 index, const sead::Vector3f& position, const sead::Vector3f& direction,
                      f32 angle, f32 length, const sead::Color4f& diffuse, f32 dist_damp,
                      f32 angle_damp, bool enable, const sead::Color4f& specular);
    void setPointLight(s32 index, const sead::Vector3f& position, f32 radius,
                       const sead::Color4f& diffuse, f32 damp, bool enable,
                       const sead::Color4f& specular, f32 specular_size);
};

}  // namespace agl::lght
