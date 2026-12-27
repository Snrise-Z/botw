#include "gsys/gsysLightRigObj.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "gsys/gsysLightRig.h"
#include "gsys/gsysMaskedSpotLight.h"
#include "gsys/gsysModelUnit.h"
#include "gsys/gsysPointLight.h"
#include "gsys/gsysSpotLight.h"

namespace gsys {

template <typename T>
const agl::env::TypeInfo* LightRigObj<T>::sTypeInfo = nullptr;

// NON_MATCHING: The compiler hoists the offset loads and shares the X translation add instead
// of Z. Some adds swap operands without reassociating the dot products. The default case reuses
// the fixed-color specular test, the material color setup is rescheduled and the second phase
// uses different registers.
template <typename T>
void LightRigObj<T>::updateFromModel(ModelUnit* unit, u32 flags, f32 value) {
    if (!unit->isBoneVisible(mBoneIndex))
        return;

    if (!getRig()->isEnable())
        return;

    mDrawFlags = unit->getVisibilityMask() & flags;

    sead::Matrix34f mtx;
    unit->safeGetBoneWorldMatrix(&mtx, mBoneIndex);

    sead::Vector3f position;
    if (getRig()->mIsOffsetWorld.ref())
        position = getRig()->mOffset.ref() + mtx.getTranslation();
    else
        position.setMul(mtx, getRig()->mOffset.ref());

    sead::Color4f diffuse;
    sead::Color4f specular = sead::Color4f::cBlack;

    const bool individual_specular = getRig()->mSpecular.ref() && getRig()->mIndvSpecCol.ref();

    f32 length;
    switch (getRig()->mAnmType.ref()) {
    case 0:
        diffuse = getRig()->mColor.ref();
        length = getRig()->mRadius.ref();
        if (individual_specular)
            specular = getRig()->mSpecularColor.ref();
        break;
    case 1: {
        sead::GlobalRandom* random = sead::GlobalRandom::instance();
        // Convert signed phase increments before wrapping them into the 32-bit angle indices.
        const f32 step = value * sead::Mathf::pi();
        const f32 phase_scale = sead::Mathf::cHalfRoundIdx / sead::Mathf::pi();
        const f32 cycle_a = getRig()->mCycleA.ref() + random->getF32() * getRig()->mCycleAR.ref();
        mPhaseA += u32(s64(step * cycle_a * phase_scale));
        const f32 cycle_b = getRig()->mCycleB.ref() + random->getF32() * getRig()->mCycleBR.ref();
        mPhaseB += u32(s64(step * cycle_b * phase_scale));

        const f32 factor = sead::Mathf::sinIdx(mPhaseB + mPhaseA) * 0.5f + 0.5f;
        const f32 radius = getRig()->mRadius.ref();
        const f32 radius_offset = getRig()->mRadiusOffset.ref() * factor;
        // The original scales the colour offset component-wise instead of calling
        // sead::operator*(Color4f, f32).
        const sead::Color4f& color_offset_src = getRig()->mColorOffset.ref();
        const sead::Color4f offset(color_offset_src.r * factor, color_offset_src.g * factor,
                                   color_offset_src.b * factor, color_offset_src.a * factor);
        diffuse = getRig()->mColor.ref() + offset;
        if (individual_specular)
            specular = getRig()->mSpecularColor.ref() + offset;
        length = radius + radius_offset;
        break;
    }
    case 2: {
        if (getRig()->mMaterialColor) {
            const sead::Color4f color(getRig()->mMaterialColor->x, getRig()->mMaterialColor->y,
                                      getRig()->mMaterialColor->z, 1.0f);
            diffuse = getRig()->mColor.ref() * color;
        } else {
            diffuse = sead::Color4f::cBlack;
        }
        length = getRig()->mRadius.ref();
        if (individual_specular)
            specular = getRig()->mSpecularColor.ref();
        break;
    }
    default:
        length = position.z;
        break;
    }

    if (getRig()->mSpecular.ref() && !getRig()->mIndvSpecCol.ref())
        specular = diffuse;

    const f32 radius = getRig()->mRadius.ref();
    const f32 inv_radius = radius == 0.0f ? 1.0f : 1.0f / radius;

    getRig()->updateObj_(this, mtx, diffuse, specular, position, length, length * inv_radius);
}

template <typename T>
s32 LightRigObj<T>::getTypeID() const {
    return sTypeInfo->id;
}

template class LightRigObj<PointLight>;
template class LightRigObj<SpotLight>;
template class LightRigObj<MaskedSpotLight>;

}  // namespace gsys
