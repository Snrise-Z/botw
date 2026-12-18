#include "gsys/gsysLightRigObj.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "gsys/gsysLightRig.h"
#include "gsys/gsysMaskedSpotLight.h"
#include "gsys/gsysModelUnit.h"

namespace gsys {

// NON_MATCHING: semantically identical; the compiler keeps fewer temporaries live across the
// function calls (so it needs fewer spills) and arranges the shared specular and animation-case
// tails differently, which leaves only the register allocation and instruction schedule different.
template <typename T>
void LightRigObj<T>::updateFromModel(ModelUnit* unit, u32 flags, f32 value) {
    if (!unit->isBoneVisible(mModelUnitIndex))
        return;

    if (!getRig()->isEnable())
        return;

    mDrawFlags = unit->getVisibilityMask() & flags;

    sead::Matrix34f mtx;
    unit->safeGetBoneWorldMatrix(&mtx, mModelUnitIndex);

    sead::Vector3f position;
    if (getRig()->mIsOffsetWorld.ref())
        position = getRig()->mOffset.ref() + mtx.getTranslation();
    else
        position.setMul(mtx, getRig()->mOffset.ref());

    sead::Color4f diffuse = sead::Color4f::cBlack;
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
        // Scales a radian phase angle into sead's 32-bit angle index space, as
        // sead::Mathf::rad2idx does, but the phase counters are signed.
        const f32 phase_scale = sead::Mathf::cHalfRoundIdx / sead::Mathf::pi();
        const f32 cycle_a = random->getF32();
        mFrame += static_cast<s32>(sead::Mathf::pi() * value *
                                   (getRig()->mCycleA.ref() + getRig()->mCycleAR.ref() * cycle_a) *
                                   phase_scale);
        const f32 cycle_b = random->getF32();
        mFrame2 += static_cast<s32>(sead::Mathf::pi() * value *
                                    (getRig()->mCycleB.ref() + getRig()->mCycleBR.ref() * cycle_b) *
                                    phase_scale);
        const f32 factor = sead::Mathf::sinIdx(mFrame2 + mFrame) * 0.5f + 0.5f;
        // The original scales the colour offset component-wise instead of calling
        // sead::operator*(Color4f, f32).
        const sead::Color4f& color_offset_src = getRig()->mColorOffset.ref();
        const sead::Color4f offset(color_offset_src.r * factor, color_offset_src.g * factor,
                                   color_offset_src.b * factor, color_offset_src.a * factor);
        diffuse = getRig()->mColor.ref() + offset;
        if (individual_specular)
            specular = getRig()->mSpecularColor.ref() + offset;
        length = getRig()->mRadius.ref() + getRig()->mRadiusOffset.ref() * factor;
        break;
    }
    case 2: {
        if (getRig()->mMaterialColor) {
            const sead::Color4f color(getRig()->mMaterialColor->x, getRig()->mMaterialColor->y,
                                      getRig()->mMaterialColor->z, 1.0f);
            diffuse = getRig()->mColor.ref() * color;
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

    f32 inv_radius = 1.0f;
    if (getRig()->mRadius.ref() != 0.0f)
        inv_radius = 1.0f / getRig()->mRadius.ref();

    getRig()->updateObj_(this, mtx, diffuse, specular, position, length, length * inv_radius);
}

template <typename T>
s32 LightRigObj<T>::getTypeID() const {
    return sTypeInfo->id;
}

template class LightRigObj<MaskedSpotLight>;

}  // namespace gsys
