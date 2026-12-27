#include "KingSystem/Graphics/aglProjectionShadow.h"

#include <math/seadMathCalcCommon.h>
#include <nvn/nvn.h>

namespace agl::sdw {

inline void ProjectionShadow::updateWrapMode_() {
    auto& sampler = mTextureSampler.mSamplerObject;
    const auto wrap = mRepeat.ref() ? NVN_WRAP_MODE_REPEAT : NVN_WRAP_MODE_CLAMP_TO_EDGE;
    sampler.mWrapModeS = wrap;
    sampler.mWrapModeT = wrap;
    sampler.mWrapModeR = wrap;
    mTextureSampler.setDirtyFlag(2);
}

inline void ProjectionShadow::updateFilter_(bool trilinear) {
    auto& sampler = mTextureSampler.mSamplerObject;
    sampler.mMagFilter = 1;
    sampler.mMinFilter = 1;
    sampler.mMipFilter = trilinear ? 2 : 1;
    mTextureSampler.setDirtyFlag(4);
}

inline void ProjectionShadow::resetAnimation_() {
    mAnimTranslation.set(sead::Vector2f::zero);
    mAnimRotation = 0.0f;
    mSwingOffset.set(sead::Vector2f::zero);
    mSwingPhase.set(sead::Vector2f::zero);
}

inline void ProjectionShadow::calcBiasMatrix_() {
    mBiasMatrix.makeR({0.0f, 0.0f, mBiasRotation.ref() + mAnimRotation});
    const auto& scale = mBiasScale.ref();
    mBiasMatrix.scaleBases(0.5f / scale.x, -0.5f / scale.y, 1.0f);
    const auto& bias = mBiasTranslation.ref();
    mBiasMatrix(0, 3) += bias.x + 0.5f + mAnimTranslation.x + mSwingOffset.x;
    mBiasMatrix(1, 3) += bias.y + 0.5f + mAnimTranslation.y + mSwingOffset.y;
}

// NON_MATCHING: The final bias transform combines the last two matrix stores and schedules
// the two translation calculations differently.
ProjectionShadow::ProjectionShadow()
    : IParameterIO("aglprojsdw", 0), mParamObj(this),
      mBiasScale(sead::Vector2f::ones, "bias_scale", "テクスチャSRT Scale", &mParamObj),
      mAnimTransVelocity(sead::Vector2f::zero, "anim_trans_vel", "スクロールアニメーション",
                         &mParamObj),
      mSwingCycleX(0, "anim_swing_cyc_x", "揺れアニメーション周期X", &mParamObj),
      mSwingCycleY(0, "anim_swing_cyc_y", "揺れアニメーション周期Y", &mParamObj),
      mSwingAmplitude(sead::Vector2f::zero, "anim_swing_amp", "揺れアニメーション幅", &mParamObj),
      mBiasTranslation(sead::Vector2f::zero, "bias_trans", "テクスチャSRT Trans", &mParamObj),
      mAnimRotationSpeed(0.0f, "anim_rot_speed", "回転アニメーション", &mParamObj),
      mBiasRotation(0.0f, "bias_rotate", "テクスチャSRT Rotate", &mParamObj),
      mRepeat(false, "repeat", "Repeat", &mParamObj), mUseTrilinear(false),
      mBiasRotationDegrees(0.0f), mAnimRotationSpeedDegrees(0.0f) {
    addObj(&mParamObj, "projection_shadow");
    updateWrapMode_();
    updateFilter_(false);
    resetAnimation_();
    calcBiasMatrix_();
}

ProjectionShadow::~ProjectionShadow() = default;

// NON_MATCHING: The default vector loads and scale divisions are interleaved differently
// with the parameter resets and the translation stores.
const sead::Matrix34f& ProjectionShadow::resetBiasMatrix() {
    mBiasRotation = 0.0f;
    mBiasScale.ref().set(sead::Vector2f::ones);
    mBiasTranslation = sead::Vector2f(0.0f, 0.0f);
    mAnimTransVelocity = sead::Vector2f(0.0f, 0.0f);
    mAnimRotationSpeed = 0.0f;
    mSwingAmplitude = sead::Vector2f(0.0f, 0.0f);
    mSwingCycleX = 0;
    mSwingCycleY = 0;
    resetAnimation_();
    calcBiasMatrix_();
    return mBiasMatrix;
}

// NON_MATCHING: The matrix address is formed at return rather than kept across the sine and
// cosine calls. The final matrix stores are also grouped differently.
const sead::Matrix34f& ProjectionShadow::updateBiasMatrix(f32 step) {
    // Wrap the previous frame's offsets once before advancing the animation.
    if (mAnimTranslation.x < 0.0f)
        mAnimTranslation.x += 1.0f;
    if (mAnimTranslation.y < 0.0f)
        mAnimTranslation.y += 1.0f;
    if (mAnimTranslation.x > 1.0f)
        mAnimTranslation.x -= 1.0f;
    if (mAnimTranslation.y > 1.0f)
        mAnimTranslation.y -= 1.0f;
    mAnimTranslation += mAnimTransVelocity.ref() * step * (1.0f / 60.0f);

    if (mAnimRotation > sead::Mathf::pi())
        mAnimRotation -= sead::Mathf::pi2();
    if (mAnimRotation < -sead::Mathf::pi())
        mAnimRotation += sead::Mathf::pi2();
    mAnimRotation += mAnimRotationSpeed.ref() * step / 60.0f;

    if (mSwingCycleX.ref() > 1) {
        mSwingPhase.x += step * sead::Mathf::pi2() / mSwingCycleX.ref();
        mSwingOffset.x = mSwingAmplitude.ref().x * sead::Mathf::cos(mSwingPhase.x);
    }
    if (mSwingCycleY.ref() > 1) {
        mSwingPhase.y += step * sead::Mathf::pi2() / mSwingCycleY.ref();
        mSwingOffset.y = mSwingAmplitude.ref().y * sead::Mathf::sin(mSwingPhase.y);
    }
    calcBiasMatrix_();
    return mBiasMatrix;
}

// NON_MATCHING: The inlined bias calculation stores X translation earlier and combines
// the constant entries at the end of the third row.
void ProjectionShadow::postRead_() {
    mBiasRotationDegrees = sead::Mathf::rad2deg(mBiasRotation.ref());
    mAnimRotationSpeedDegrees = sead::Mathf::rad2deg(mAnimRotationSpeed.ref());
    updateWrapMode_();
    updateFilter_(mUseTrilinear);
    resetAnimation_();
    calcBiasMatrix_();
}

void ProjectionShadow::Parameter::postRead_() {
    mParamIO->postRead_();
}

}  // namespace agl::sdw
