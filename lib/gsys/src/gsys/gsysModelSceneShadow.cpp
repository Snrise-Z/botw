#include <gsys/gsysModelSceneShadow.h>

#include <math/seadMathCalcCommon.h>

namespace gsys {

f32 ModelSceneShadow::ProjectionShadowInfo::getDensity(s32 type) const {
    const Projection* projection;
    if (type == 1 && mProjectionShadowValid)
        projection = &mProjectionShadow;
    else
        projection = &mNormalProjection;

    const f32 density = sead::Mathf::clamp(projection->mDensity, 0.0f, 1.0f);

    f32 scale;
    if (type == 1)
        scale = mProjectionDensityScale;
    else
        scale = mNormalDensityScale;

    return density * sead::Mathf::clamp(scale, 0.0f, 1.0f);
}

}  // namespace gsys
