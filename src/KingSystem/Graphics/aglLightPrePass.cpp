#include "KingSystem/Graphics/aglLightPrePass.h"

#include <cstring>
#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <lght/aglLightPrePassLightMgr.h>
#include <math/seadMathCalcCommon.h>
#include <nvn/nvn.h>
#include <utility/aglDevTools.h>
#include <utility/aglPrimitiveShape.h>

namespace agl::lght {

namespace {

void setShadowWrap(TextureSampler* sampler) {
    sampler->mSamplerObject.mWrapModeS = NVN_WRAP_MODE_CLAMP_TO_BORDER;
    sampler->mSamplerObject.mWrapModeT = NVN_WRAP_MODE_CLAMP_TO_BORDER;
    sampler->mSamplerObject.mWrapModeR = NVN_WRAP_MODE_CLAMP_TO_BORDER;
    sampler->setDirtyFlag(2);
}

void setShadowBorder(TextureSampler* sampler, const sead::Color4f& color) {
    std::memcpy(sampler->mSamplerObject.mBorderColor, &color, sizeof(color));
    sampler->setDirtyFlag(0x20);
}

void markShadowCompareDirty(TextureSampler* sampler) {
    sampler->markCompareDirty();
    sampler->setDirtyFlag(0x10);
}

void setShadowCompareFunc(TextureSampler* sampler, NVNcompareFunc func) {
    sampler->mSamplerObject.mCompareFunc = func;
    markShadowCompareDirty(sampler);
}

template <typename Light>
void setShadowMap(Light* light, s32 view_index, const TextureSampler* sampler,
                  const sead::Matrix44f& matrix, bool black_border) {
    light->getUbo(view_index)->mShadowMapSampler = sampler;
    light->getUbo(view_index)->mShadowMtx = matrix;
    setShadowBorder(light->getUbo(view_index)->mShadowCompareSampler,
                    black_border ? sead::Color4f::cBlack : sead::Color4f::cWhite);
}

// Each view owns its comparison sampler, but only borrows the light's shadow map.
template <typename Light>
void initShadowSamplers(Light& light, sead::Heap* heap, const sead::Color4f& border) {
    const u32 num_views = light.mViewNum;
    auto* ubos = light.mUbos;
    for (u32 i = 0; i < num_views; ++i) {
        auto& ubo = ubos[i];
        ubo.mShadowMapSampler = nullptr;
        ubo.mShadowCompareSampler = new (heap, 8) TextureSampler;
        setShadowWrap(ubo.mShadowCompareSampler);
        setShadowBorder(ubo.mShadowCompareSampler, border);
        markShadowCompareDirty(ubo.mShadowCompareSampler);
        setShadowCompareFunc(ubo.mShadowCompareSampler, NVN_COMPARE_FUNC_LEQUAL);
    }
}

template <typename Light>
void destroyShadowSamplers(Light& light) {
    const u32 num_views = light.mViewNum;
    auto* ubos = light.mUbos;
    for (u32 i = 0; i != num_views; ++i)
        delete ubos[i].mShadowCompareSampler;
}

// The volume mesh is a unit cube centered on the origin. Fit it to the far plane and extend it
// from the light's origin along the negative Z axis of its camera.
sead::Matrix44f getVolumeMatrix(const LightPrePass::ProjLight& light,
                                const cull::ViewFrustumCulling& frustum) {
    sead::Matrix34f world;
    world.makeIdentity();
    {
        sead::LookAtCamera camera(light.mProjectionOrigin,
                                  light.mProjectionOrigin + light.mNormalizedDirection,
                                  light.mNormalizedUp);
        camera.updateViewMatrix();
        auto inverse = camera.getMatrix();
        inverse.setInverse(inverse);
        world.setMul(world, inverse);
    }

    sead::Matrix34f transform;
    transform.makeS(light.mFar, light.mFar, light.mFar);
    world.setMul(world, transform);
    const f32 height = 2.0f * light.mFarHalfHeightRatio;
    transform.makeS(height * light.mAspect, height, 1.0f);
    world.setMul(world, transform);
    transform.makeT(0.0f, 0.0f, -0.5f);
    world.setMul(world, transform);

    sead::Matrix34f view;
    view.setMul(frustum.mViewMatrix, world);
    sead::Matrix44f volume;
    volume.setMul(frustum.mProjectionMatrix, view);
    return volume;
}

sead::Matrix44f getTextureMatrix(const LightPrePass::ProjLight& light,
                                 const sead::Vector3f& position, const sead::Vector3f& direction,
                                 const sead::Vector3f& up) {
    sead::Matrix34f view;
    {
        sead::LookAtCamera camera(position, position + direction, up);
        camera.updateViewMatrix();
        view = camera.getMatrix();
    }

    sead::Matrix44f matrix;
    if (light.mEnabled & LightPrePass::ProjLight::Flag_Ortho) {
        sead::OrthoProjection projection(light.mNear, light.mFar, light.mFarHalfHeight,
                                         -light.mFarHalfHeight, light.mFarHalfWidth,
                                         -light.mFarHalfWidth);
        matrix.setMul(projection.getProjectionMatrix(), view);
    } else {
        sead::PerspectiveProjection projection(light.mNear, light.mFar, light.mFovy, light.mAspect);
        matrix.setMul(projection.getProjectionMatrix(), view);
    }

    // Map clip X and Y to texture coordinates without remapping depth.
    const sead::Matrix44f ndc_to_uv(0.5f, 0, 0, 0.5f, 0, -0.5f, 0, 0.5f, 0, 0, 1, 0, 0, 0, 0, 1);
    matrix.setMul(ndc_to_uv, matrix);
    return matrix;
}

}  // namespace

// NON_MATCHING: Angle, attenuation and shadow defaults are paired into different stores.
void LightPrePass::setSpotLight(s32 index, const sead::Vector3f& position,
                                const sead::Vector3f& direction, f32 angle, f32 length,
                                const sead::Color4f& diffuse, f32 dist_damp, f32 angle_damp,
                                bool enable_specular, const sead::Color4f& specular) {
    auto* mgr = castLightMgr_<SpotLightMgr>(mSpotLightMgr);
    auto* light = mgr->getLight(index);
    light->mPosition = position;
    light->mDirection = direction;
    light->mHalfAngle = angle;
    light->mLength = length;
    light->mDiffuse = diffuse;
    light->mDistDamp = dist_damp;
    light->mAngleDamp = angle_damp;
    if (enable_specular)
        light->mEnabled |= 2;
    else
        light->mEnabled &= ~2;
    light->mVisibleFlags = ~0u;
    light->mSpecular = specular;
    light->mShadowType = ShadowType::Normal;
    light->mShadowSampleOffset = 0.5f;
    const u32 num_views = light->mViewNum;
    auto* ubos = light->mUbos;
    for (u32 i = 0; i < num_views; ++i)
        ubos[i].mShadowMapSampler = nullptr;
    light->mDirection.normalize();
}

void LightPrePass::setSpotLightShadowMap(s32 index, s32 view_index, const TextureSampler* sampler,
                                         const sead::Matrix44f& matrix, bool black_border) {
    auto* mgr = castLightMgr_<SpotLightMgr>(mSpotLightMgr);
    setShadowMap(mgr->getLight(index), view_index, sampler, matrix, black_border);
}

void LightPrePass::setSpotLightShadowType(s32 index, ShadowType type, f32 sample_offset) {
    auto* mgr = castLightMgr_<SpotLightMgr>(mSpotLightMgr);
    auto* light = mgr->getLight(index);
    light->mShadowType = type;
    light->mShadowSampleOffset = sample_offset;
}

void LightPrePass::setProjLightShadowMap(s32 index, s32 view_index, const TextureSampler* sampler,
                                         const sead::Matrix44f& matrix, bool black_border) {
    auto* mgr = castLightMgr_<ProjLightMgr>(mProjLightMgr);
    setShadowMap(mgr->getLight(index), view_index, sampler, matrix, black_border);
}

void LightPrePass::setProjLightShadowType(s32 index, ShadowType type, f32 sample_offset) {
    auto* mgr = castLightMgr_<ProjLightMgr>(mProjLightMgr);
    auto* light = mgr->getLight(index);
    light->mShadowType = type;
    light->mShadowSampleOffset = sample_offset;
}

void LightPrePass::getSpotLightInfo(s32 index, LightInfo* info) const {
    const auto* mgr = castLightMgr_<SpotLightMgr>(mSpotLightMgr);
    const auto* light = mgr->getLight(index);
    info->mType = u32(LightType::Spot);
    info->mIsOrtho = false;
    info->mPosition = light->mPosition;
    info->mDirection = light->mDirection;
    info->mUp = {0.0f, 1.0f, 0.0f};
    info->mNear = 0.1f;
    info->mFar = light->mLength;
    info->mFovy = 2.0f * light->mHalfAngle;
    info->mAspect = 1.0f;
}

void LightPrePass::getProjLightInfo(s32 index, LightInfo* info) const {
    const auto* mgr = castLightMgr_<ProjLightMgr>(mProjLightMgr);
    const auto* light = mgr->getLight(index);
    info->mType = u32(LightType::Projected);
    info->mIsOrtho = (light->mEnabled & ProjLight::Flag_Ortho) != 0;
    info->mPosition = light->mPosition;
    info->mDirection = light->mDirection;
    info->mUp = light->mUp;
    info->mNear = light->mNear;
    info->mFar = light->mFar;
    info->mFovy = light->mFovy;
    info->mAspect = light->mAspect;
    info->mTop = light->mTop;
    info->mBottom = light->mBottom;
    info->mLeft = light->mLeft;
    info->mRight = light->mRight;
}

const ShaderProgram* LightPrePass::getShader(LightType type, bool specular, bool has_specular_size,
                                             bool has_texture, bool transform_texture,
                                             ShadowType shadow, bool ortho, bool hdr) {
    const ShaderProgram* program = nullptr;
    GetShader_(&program, type, specular, has_specular_size, has_texture, transform_texture, shadow,
               ortho, hdr);
    return program;
}

void LightPrePass::PointLightMgr::initPrepareImpl_(sead::Heap* heap) {
    mVertexAttribute.create(1, heap);
    mVertexAttribute.setVertexStream(0, &utl::PrimitiveShape::instance()->getSphereVtxBuffer(), 0);
    mVertexAttribute.setUp();
}

void LightPrePass::PointLightMgr::initImpl_(PointLight& light, sead::Heap*) {
    light.mEnabled = 3;
    light.mPosition = sead::Vector3f::zero;
    light.mRadius = 1.0f;
    light.mDiffuse = sead::Color4f::cWhite;
    light.mSpecular = sead::Color4f::cBlack;
    light.mDamp = 2.0f;
    light.mSpecularSize = 0.1f;
}

void LightPrePass::PointLightMgr::initViewUboImpl_(UniformBlock* ubo, sead::Heap* heap) {
    ubo->startDeclare(5, heap);
    for (s32 i = 0; i < 5; ++i)
        ubo->declare_(UniformBlock::Type_Vec4, 1, 0, 1);
}

void LightPrePass::PointLightMgr::destroyFinishImpl_() {
    mVertexAttribute.destroy();
}

bool LightPrePass::PointLightMgr::calcViewImpl_(PointLight& light, s32, const Context& context) {
    return context.mViewFrustum.isInside(light.mPosition, light.mRadius);
}

// NON_MATCHING: The axis matrix's translation and unit diagonal stores are interleaved differently.
void LightPrePass::PointLightMgr::drawDebugImpl_(DrawContext* draw_context, const PointLight& light,
                                                 s32, const Context& context) const {
    const auto& frustum = context.mViewFrustum;
    utl::DevTools::drawPointLight(draw_context, light.mPosition, light.mRadius, light.mDiffuse,
                                  frustum.mViewMatrix, frustum.mProjectionMatrix);
    utl::DevTools::drawPointLight(draw_context, light.mPosition, light.mSpecularSize,
                                  light.mSpecular, frustum.mViewMatrix, frustum.mProjectionMatrix);
    utl::DevTools::beginDrawImm(draw_context, frustum.mViewMatrix, frustum.mProjectionMatrix);
    sead::Matrix34f transform;
    transform.makeT(light.mPosition);
    utl::DevTools::drawAxisImm(draw_context, transform, light.mRadius, 1.0f, 1.0f);
}

void LightPrePass::PointLightMgr::drawDebugTestImpl_(DrawContext* draw_context,
                                                     const PointLight& light, s32,
                                                     const Context& context) const {
    const auto& frustum = context.mViewFrustum;
    utl::DevTools::drawPointLight(draw_context, light.mPosition, light.mSpecularSize,
                                  light.mSpecular, frustum.mViewMatrix, frustum.mProjectionMatrix);
}

void LightPrePass::PointLightMgr::genMessageImpl_(sead::hostio::Context*, PointLight&, s32) {}

s32 LightPrePass::PointLightMgr::getLightType() const {
    return s32(LightType::Point);
}

sead::SafeString LightPrePass::PointLightMgr::getLabel() const {
    return "PointLight";
}

void LightPrePass::SpotLightMgr::initPrepareImpl_(sead::Heap* heap) {
    mVertexAttribute.create(1, heap);
    mVertexAttribute.setVertexStream(0, &utl::PrimitiveShape::instance()->getConeVtxBuffer(), 0);
    mVertexAttribute.setUp();
}

void LightPrePass::SpotLightMgr::initImpl_(SpotLight& light, sead::Heap* heap) {
    light.mEnabled = 3;
    light.mPosition = sead::Vector3f::zero;
    light.mDirection = -sead::Vector3f::ey;
    light.mHalfAngle = sead::Mathf::piHalf();
    light.mLength = 5.0f;
    light.mDistDamp = 1.0f;
    light.mAngleDamp = 0.5f;
    initShadowSamplers(light, heap, sead::Color4f::cWhite);
}

void LightPrePass::SpotLightMgr::initViewUboImpl_(UniformBlock* ubo, sead::Heap* heap) {
    ubo->startDeclare(3, heap);
    ubo->declare_(UniformBlock::Type_Mat44, 4, 0, 1);
    ubo->declare_(UniformBlock::Type_Mat44, 4, 0, 1);
    ubo->declare_(UniformBlock::Type_Vec4, 7, 0, 1);
}

// NON_MATCHING: The sampler loop swaps the view-count decrement and the UBO pointer increment.
void LightPrePass::SpotLightMgr::destroyImpl_(SpotLight& light) {
    destroyShadowSamplers(light);
}

void LightPrePass::SpotLightMgr::destroyFinishImpl_() {
    mVertexAttribute.destroy();
}

bool LightPrePass::SpotLightMgr::calcViewImpl_(SpotLight& light, s32, const Context& context) {
    return context.mViewFrustum.isInside(light.mPosition, light.mLength);
}

void LightPrePass::SpotLightMgr::drawDebugImpl_(DrawContext* draw_context, const SpotLight& light,
                                                s32, const Context& context) const {
    auto direction = light.mDirection;
    if (direction.equals(sead::Vector3f::ey, 0.01f))
        direction.set(0.01f, 0.99f, -0.01f);
    direction.normalize();
    const auto& frustum = context.mViewFrustum;
    utl::DevTools::drawSpotLight(draw_context, light.mPosition, direction, light.mDiffuse,
                                 light.mHalfAngle, light.mLength, frustum.mViewMatrix,
                                 frustum.mProjectionMatrix);
}

void LightPrePass::SpotLightMgr::genMessageImpl_(sead::hostio::Context*, SpotLight&, s32) {}

s32 LightPrePass::SpotLightMgr::getLightType() const {
    return s32(LightType::Spot);
}

sead::SafeString LightPrePass::SpotLightMgr::getLabel() const {
    return "SpotLight";
}

void LightPrePass::ProjLightMgr::initPrepareImpl_(sead::Heap* heap) {
    mVertexAttribute.create(1, heap);
    mVertexAttribute.setVertexStream(0, &utl::PrimitiveShape::instance()->getCubeVtxBuffer(), 0);
    mVertexAttribute.setUp();
}

// NON_MATCHING: A combined FOV/aspect store changes the scheduling of the other light defaults.
void LightPrePass::ProjLightMgr::initImpl_(ProjLight& light, sead::Heap* heap) {
    light.mEnabled = 0xb;
    light.mPosition = sead::Vector3f::zero;
    light.mDirection = -sead::Vector3f::ey;
    light.mUp = sead::Vector3f::ey;
    light.mDiffuse = sead::Color4f::cWhite;
    light.mSpecular = sead::Color4f::cBlack;
    light.mNear = 0.4f;
    light.mFar = 2.0f;
    light.mFovy = sead::Mathf::pi() / 4.0f;
    light.mAspect = 0.7f;
    light.mTop = 0.5f;
    light.mBottom = -0.5f;
    light.mLeft = -0.8f;
    light.mRight = 0.8f;
    light.mDistDamp = 1.0f;
    light.mTextureOffset = sead::Vector2f::zero;
    light.mTextureScale.set(1.0f, 1.0f);
    light.mHasTexture = false;
    light.mHasTextureOverride = false;
    light.mTextureOverrideFile = nullptr;
    initShadowSamplers(light, heap, sead::Color4f::cBlack);
}

void LightPrePass::ProjLightMgr::initViewUboImpl_(UniformBlock* ubo, sead::Heap* heap) {
    ubo->startDeclare(4, heap);
    ubo->declare_(UniformBlock::Type_Mat44, 4, 0, 1);
    ubo->declare_(UniformBlock::Type_Mat44, 4, 0, 1);
    ubo->declare_(UniformBlock::Type_Mat44, 4, 0, 1);
    ubo->declare_(UniformBlock::Type_Vec4, 7, 0, 1);
}

// NON_MATCHING: The sampler loop swaps the view-count decrement and the UBO pointer increment.
void LightPrePass::ProjLightMgr::destroyImpl_(ProjLight& light) {
    destroyShadowSamplers(light);
}

void LightPrePass::ProjLightMgr::destroyFinishImpl_() {
    mVertexAttribute.destroy();
}

bool LightPrePass::ProjLightMgr::calcViewImpl_(ProjLight& light, s32, const Context& context) {
    return context.mViewFrustum.isInside(light.mBounds.getMin(), light.mBounds.getMax());
}

// NON_MATCHING: The clip-to-UV matrix multiply stays out of line; volume matrix scheduling differs.
void LightPrePass::ProjLightMgr::updateUBO_(const ProjLight& light, s32 view_index,
                                            const Context& context) const {
    const auto& block = light.getUbo(view_index)->mBlock;
    const auto set_param = [&](s32 index, const sead::Vector4f& value) {
        block.setData_(block.mGpuAddr, 3, &value, index, 1);
    };
    const auto set_matrix = [&](s32 index, const sead::Matrix44f& matrix) {
        block.setData_(block.mGpuAddr, index, &matrix, 0, 4);
    };
    block.dcbz(0);

    const f32 near_ratio = light.mNear / light.mFar;
    const f32 inv_depth = 1.0f / (light.mFar - light.mNear);
    const auto& diffuse = light.mDiffuse;
    const f32 damp = light.mDistDamp <= 0.0f ? 0.001f : light.mDistDamp;
    set_param(0, {diffuse.r, diffuse.g, diffuse.b, damp});
    set_param(4, {inv_depth * light.mNear + 1.0f, near_ratio, inv_depth, 0.0f});

    if (light.mEnabled & ProjLight::Flag_Specular) {
        const auto& color = light.mSpecular;
        sead::Vector4f specular(color.r, color.g, color.b, 0.0f);
        if (!(mLightPrePass->mFlags & Flag_Hdr) && !light.mHasTexture) {
            const f32 luminance = color.r * 0.298912f + color.g * 0.586611f + color.b * 0.114478f;
            specular.x = color.a * luminance;
        }
        set_param(1, specular);
    }

    const auto& frustum = context.mViewFrustum;
    const auto& view = frustum.mViewMatrix;
    sead::Vector3f position, direction;
    position.setMul(view, light.mProjectionOrigin);
    direction.setRotated(view, light.mNormalizedDirection);
    direction.normalize();
    if (light.mEnabled & ProjLight::Flag_Ortho)
        set_param(3, {direction.x, direction.y, direction.z, 0.0f});
    else
        set_param(2, {position.x, position.y, position.z, 0.0f});

    set_matrix(0, getVolumeMatrix(light, frustum));
    sead::Vector3f up;
    up.setRotated(view, light.mNormalizedUp);
    set_matrix(1, getTextureMatrix(light, position, direction, up));

    if (light.mEnabled & ProjLight::Flag_TextureTransform) {
        const auto inverse_scale = [](f32 scale) {
            return scale != 0.0f ? 1.0f / scale : 10000.0f;
        };
        set_param(6, {-light.mTextureOffset.x, -light.mTextureOffset.y,
                      inverse_scale(light.mTextureScale.x), inverse_scale(light.mTextureScale.y)});
    }

    if (light.getUbo(view_index)->mShadowMapSampler) {
        auto inverse = view;
        inverse.setInverse(inverse);
        sead::Matrix44f shadow;
        shadow.setMul(light.getUbo(view_index)->mShadowMtx, inverse);
        set_matrix(2, shadow);

        const auto& texture = light.getUbo(view_index)->mShadowMapSampler->getTextureData();
        const f32 offset = light.mShadowSampleOffset;
        const f32 dx = offset / static_cast<f32>(sead::Mathu::max(texture.getWidth(), 1u));
        const u32 height = sead::Mathi::max(texture.getMinHeight_(), texture.getHeight());
        const f32 dy = offset / static_cast<f32>(height);
        set_param(5, {dx, dy, 0.0f, 0.0f});
    }
}

void LightPrePass::ProjLightMgr::drawDebugImpl_(DrawContext* draw_context, const ProjLight& light,
                                                s32, const Context& context) const {
    const auto& frustum = context.mViewFrustum;
    utl::DevTools::drawProjLight(draw_context, light.mProjectionOrigin, light.mNormalizedDirection,
                                 light.mNormalizedUp, light.mDiffuse, light.mFovy, light.mAspect,
                                 light.mNear, light.mFar, light.mFarHalfHeight, light.mFarHalfWidth,
                                 light.mPosition, light.mEnabled & ProjLight::Flag_Ortho,
                                 frustum.mViewMatrix, frustum.mProjectionMatrix);
}

void LightPrePass::ProjLightMgr::genMessageImpl_(sead::hostio::Context*, ProjLight&, s32) {}

s32 LightPrePass::ProjLightMgr::getLightType() const {
    return s32(LightType::Projected);
}

sead::SafeString LightPrePass::ProjLightMgr::getLabel() const {
    return "ProjLight";
}

}  // namespace agl::lght
