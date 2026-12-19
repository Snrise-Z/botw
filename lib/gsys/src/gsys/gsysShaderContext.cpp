#include <gsys/gsysShaderContext.h>

#include <new>

#include <common/aglRenderBuffer.h>
#include <common/aglShaderLocation.h>
#include <environment/aglFog.h>
#include <environment/aglLight.h>
#include <g3d/aglShaderUtilG3D.h>
#include <gfx/seadViewport.h>
#include <nn/g3d/MaterialObj.h>
#include <nn/g3d/MaterialObjData.h>
#include <nn/gfx/gfx_Buffer.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "gsys/gsysAmbientLightFields.h"
#include "gsys/gsysDirectionalLightFields.h"
#include "gsys/gsysEnvObjSetMgrFields.h"
#include "gsys/gsysHemisphereLightFields.h"
#include "gsys/gsysModelNW.h"
#include "gsys/gsysModelSharedResource.h"
#include "nn/g3d/ModelObjView.h"

namespace gsys {

namespace {

/// The environment object sets of the manager, which agl::env::EnvObjSetMgr keeps private.
const EnvObjSetMgrFields& getEnvObjSetMgrFields(const agl::env::EnvObjSetMgr* mgr) {
    return *reinterpret_cast<const EnvObjSetMgrFields*>(mgr);
}

/// Writes \a value into one element of \a block.
template <typename T>
void setUniform(agl::UniformBlock& block, s32 elem_index, T value) {
    block.setData_(block.mGpuAddr, elem_index, &value, 0, 1);
}

/// Flushes the CPU cache of the view of \a block that its view index points at.
void flushUBO(const agl::UniformBlock& block) {
    const agl::GPUMemAddrBase addr(block.mMemAddr,
                                   block.mViewIndex * block.mViewStride * block.mStride);
    addr.flushCPUCache(block.mSize);
}

}  // namespace

ShaderContext::ShaderContext() : mAreaIndex(0), mSceneMaterial(nullptr) {}

ShaderContext::~ShaderContext() {
    mEnvUBOs.freeBuffer();
    mContextUBOs.freeBuffer();
}

// NON_MATCHING: only codegen differences: the compiler bases the context loop on the uniform block
// itself instead of the context element and schedules two of the flush loads before the address
// computation instead of after it.
void ShaderContext::initialize(int num_contexts, int num_views, sead::Heap* heap) {
    ModelSharedResource* resource = ModelSharedResource::instance();

    mContextUBOs.tryAllocBuffer(num_views, heap);

    for (ContextUBO& ctx : mContextUBOs) {
        ctx.mFlags = 0;
        ctx.mBlock.declare(resource->mBlock0);
        ctx.mBlock.create(heap, 2, 1);

        // The context block holds one copy of the context uniforms per view.
        for (s32 view = 0; view < 2; ++view) {
            ctx.mBlock.mViewIndex = view;
            const agl::GPUMemAddrBase addr(ctx.mBlock.mMemAddr, ctx.mBlock.mViewStride *
                                                                    ctx.mBlock.mViewIndex *
                                                                    ctx.mBlock.mStride);
            ctx.mBlock.mGpuAddr = addr.getAlignmentAddress();
            initializeContextUBO(&ctx.mBlock);
            flushUBO(ctx.mBlock);
        }
    }

    mEnvUBOs.tryAllocBuffer(num_contexts, heap);

    // The callback and the environment struct are written through the buffer again, which checks
    // the block index a second time.
    s32 i = 0;
    for (EnvUBO& env_ubo : mEnvUBOs) {
        env_ubo.mBlock.declare(resource->mBlock1);
        env_ubo.mBlock.create(heap, 2, 1);
        env_ubo.mFlags = 0;
        new (&mEnvUBOs[i].mCallback) sead::AnyDelegate1<const CallbackArg&>;
        mEnvUBOs[i].mEnvStruct = nullptr;
        mEnvUBOs[i].mEnvStructSize = 0;
        ++i;
    }
}

// Fills the static palette of the debug visualize state into the context block.
// NON_MATCHING: only codegen differences: the compiler rematerialises the palette colours inside
// the guarded initialisation instead of hoisting them out of it, which saves three instructions;
// the palette contents and the uniform writes are identical.
void ShaderContext::initializeContextUBO(agl::UniformBlock* block) {
    block->fill(0, 0);

    const sead::Vector4f ones(1.0f, 1.0f, 1.0f, 1.0f);
    block->setData_(block->mGpuAddr, 0x15, &ones, 0, 1);

    // The palette the debug visualize shader colours the visualized range with: the full, half and
    // dimmed red, green, blue and mixed primary colours, followed by black.
    static const sead::Vector4f sVisualizeColors[16] = {
        sead::Vector4f(1.0f, 0.0f, 0.0f, 1.0f), sead::Vector4f(0.0f, 1.0f, 0.0f, 1.0f),
        sead::Vector4f(0.0f, 0.0f, 1.0f, 1.0f), sead::Vector4f(1.0f, 1.0f, 0.0f, 1.0f),
        sead::Vector4f(1.0f, 0.0f, 1.0f, 1.0f), sead::Vector4f(0.0f, 1.0f, 1.0f, 1.0f),
        sead::Vector4f(0.5f, 0.0f, 0.0f, 1.0f), sead::Vector4f(0.0f, 0.5f, 0.0f, 1.0f),
        sead::Vector4f(0.0f, 0.0f, 0.5f, 1.0f), sead::Vector4f(0.5f, 0.5f, 0.0f, 1.0f),
        sead::Vector4f(0.5f, 0.0f, 0.5f, 1.0f), sead::Vector4f(0.0f, 0.5f, 0.5f, 1.0f),
        sead::Vector4f(0.2f, 0.0f, 0.0f, 1.0f), sead::Vector4f(0.0f, 0.2f, 0.0f, 1.0f),
        sead::Vector4f(0.0f, 0.0f, 0.2f, 1.0f), sead::Vector4f(0.0f, 0.0f, 0.0f, 1.0f),
    };

    for (s32 i = 0; i < 16; ++i)
        block->setData_(block->mGpuAddr, 0x22, &sVisualizeColors[i], i, 1);
}

agl::UniformBlock* ShaderContext::getContextRenderUBO(int index) const {
    mContextUBOs[index].mFlags |= 1;
    return &mContextUBOs[index].mBlock;
}

void ShaderContext::setSceneMaterial(const ModelNW* model) {
    mSceneMaterial = model;
}

void ShaderContext::setEnvStruct(int index, void* data, unsigned long size) {
    mEnvUBOs[index].mEnvStruct = data;
    mEnvUBOs[index].mEnvStructSize = size;
}

// NON_MATCHING: only codegen differences: the compiler allocates the uniform values to different
// registers and computes the block address from the uniform block pointer instead of the context
// element pointer.
void ShaderContext::clear(int area, int view) {
    mAreaIndex = area;

    for (ContextUBO& ctx : mContextUBOs) {
        agl::UniformBlock& block = ctx.mBlock;

        block.mViewIndex = view;
        const agl::GPUMemAddrBase addr(block.mMemAddr,
                                       block.mViewStride * block.mViewIndex * block.mStride);
        block.mGpuAddr = addr.getAlignmentAddress();

        setUniform(block, 0x17, sead::Vector4i(area, 0, 0, 0));
        setUniform(block, 0x18,
                   sead::Vector4f(area == 0 ? 1.0f : 0.0f, area == 1 ? 1.0f : 0.0f,
                                  area == 2 ? 1.0f : 0.0f, area == 3 ? 1.0f : 0.0f));

        ctx.mFlags = 0;
    }

    for (EnvUBO& env_ubo : mEnvUBOs) {
        agl::UniformBlock& block = env_ubo.mBlock;
        block.mViewIndex = view;
        const agl::GPUMemAddrBase addr(block.mMemAddr,
                                       block.mViewStride * block.mViewIndex * block.mStride);
        block.mGpuAddr = addr.getAlignmentAddress();

        env_ubo.mFlags = 0;
        env_ubo.mAreaOverrideIndex0 = -1;
        env_ubo.mAreaOverrideIndex1 = -1;
        env_ubo.mAreaOverrideBlend = 0.0f;
    }
}

void ShaderContext::setAreaOverride(int index, float blend, int index0, int index1) {
    EnvUBO& env_ubo = mEnvUBOs[index];
    env_ubo.mAreaOverrideIndex0 = index0;
    env_ubo.mAreaOverrideIndex1 = index1;
    env_ubo.mAreaOverrideBlend = blend;
}

void ShaderContext::calcGpuRenderBuffer(const agl::RenderBuffer& render_buffer,
                                        const sead::Viewport& viewport) {
    sead::Vector2f frame_buffer_size;
    viewport.getOnFrameBufferSize(&frame_buffer_size, render_buffer);

    const f32 width = viewport.getSizeX();
    const f32 height = viewport.getSizeY();

    const sead::Vector4f frame_buffer_params(
        frame_buffer_size.x, frame_buffer_size.y,
        frame_buffer_size.x > 0.0f ? 1.0f / frame_buffer_size.x : 0.0f,
        frame_buffer_size.y > 0.0f ? 1.0f / frame_buffer_size.y : 0.0f);
    const sead::Vector4f viewport_params(width, height, width > 0.0f ? 1.0f / width : 0.0f,
                                         height > 0.0f ? 1.0f / height : 0.0f);

    agl::UniformBlock& block = mContextUBOs.front().mBlock;
    block.setData_(block.mGpuAddr, 8, &frame_buffer_params, 0, 1);
    block.setData_(block.mGpuAddr, 9, &viewport_params, 0, 1);
}

void ShaderContext::calcGpuDepthShadow(f32 cascade0_far, f32 cascade1_far, f32 cascade2_far,
                                       f32 cascade3_far, const sead::Vector2f& texel_size) {
    agl::UniformBlock& block = mContextUBOs.front().mBlock;

    sead::Vector4f params(cascade0_far, cascade1_far, cascade2_far, cascade3_far);
    block.setData_(block.mGpuAddr, 0x12, &params, 0, 1);

    params = sead::Vector4f(texel_size.x, texel_size.y, 0.0f, 0.0f);
    block.setData_(block.mGpuAddr, 0x13, &params, 0, 1);
}

void ShaderContext::calcGpuDepthShadowCascade(int cascade_index, const sead::Matrix44f& matrix) {
    if (cascade_index > 3)
        return;

    agl::UniformBlock& block = mContextUBOs.front().mBlock;
    block.setData_(block.mGpuAddr, 0x11, &matrix, cascade_index * 4, 4);
}

void ShaderContext::calcGpuStaticDepthShadow(const sead::Matrix44f& matrix) {
    agl::UniformBlock& block = mContextUBOs.front().mBlock;
    block.setData_(block.mGpuAddr, 0x14, &matrix, 0, 4);
}

// NON_MATCHING: only codegen differences: the compiler routes the GPU address of the block
// through one extra register.
void ShaderContext::calcGpuMaskDepthShadow(int index, const sead::Matrix44f& matrix) {
    agl::UniformBlock& block = mContextUBOs.front().mBlock;
    block.setData_(block.mGpuAddr, 0x19, &matrix, index * 4, 4);
}

void ShaderContext::calcGpuProjectionShadow(const sead::Matrix34f& matrix0, f32 density0,
                                            const sead::Matrix34f& matrix1, f32 density1) {
    agl::UniformBlock& block = mContextUBOs.front().mBlock;

    block.setData_(block.mGpuAddr, 0xf, &matrix0, 0, 3);
    block.setData_(block.mGpuAddr, 0xf, &matrix1, 3, 3);

    const sead::Vector4f densities(density0, density1, 0.0f, 0.0f);
    block.setData_(block.mGpuAddr, 0x10, &densities, 0, 1);
}

void ShaderContext::calcGpuLight() {
    agl::UniformBlock& block = mContextUBOs.front().mBlock;

    const sead::Vector4f light_params(mSceneLightParams.x, mSceneLightParams.y, 1.0f, 1.0f);
    const sead::Vector4f light(mPrimaryLightDir.x, mPrimaryLightDir.y, mPrimaryLightDir.z,
                               mPrimaryLightIntensity);
    block.setData_(block.mGpuAddr, 0x15, &light_params, 0, 1);
    block.setData_(block.mGpuAddr, 0x16, &light, 0, 1);
}

// NON_MATCHING: only codegen differences: the 4x4 by 3x4 matrix product goes through sead's
// row-at-a-time multiply, so the compiler evaluates one row after the other instead of interleaving
// the arithmetic of all four rows, and the temporaries end up in different stack slots. The
// uploaded matrices and vectors are identical.
void ShaderContext::calcGpuViewFlush(int view_index, const sead::Matrix34f& view_matrix,
                                     const sead::Matrix44f& proj_matrix,
                                     const agl::cull::ViewFrustumCulling& culling, bool force,
                                     bool static_view) {
    ContextUBO& ctx = mContextUBOs[view_index];
    if (!force && (ctx.mFlags & 1) == 0)
        return;

    agl::UniformBlock& block = ctx.mBlock;

    // Keep the matrices of the previous view around when the view moved.
    if (!static_view)
        block.copyPartialTo(&block, 0, 3, 0xb, 0xe, -1, 0);

    sead::Matrix44f view_proj_matrix;
    view_proj_matrix.setMul(proj_matrix, view_matrix);

    sead::Matrix34f inv_view_matrix;
    inv_view_matrix.setInverse(view_matrix);

    block.setData_(block.mGpuAddr, 0, &view_matrix, 0, 3);
    block.setData_(block.mGpuAddr, 2, &proj_matrix, 0, 4);
    block.setData_(block.mGpuAddr, 1, &view_proj_matrix, 0, 4);
    block.setData_(block.mGpuAddr, 3, &inv_view_matrix, 0, 3);

    const f32 near = culling.mNearDistance;
    const f32 far = culling.mFarDistance;
    const sead::Vector4f depth_params(near, far, near / far, 1.0f - near / far);
    block.setData_(block.mGpuAddr, 4, &depth_params, 0, 1);

    const f32 depth_range = far - near;
    const f32 aspect = culling.mAspect;
    const sead::Vector4f depth_scale(1.0f / depth_range, near / depth_range, aspect, 1.0f / aspect);
    block.setData_(block.mGpuAddr, 5, &depth_scale, 0, 1);

    const sead::Vector4f range(depth_range, 0.0f, 0.0f, 0.0f);
    block.setData_(block.mGpuAddr, 6, &range, 0, 1);

    const f32 tan_half_fovy = culling.mTanHalfFovy;
    const sead::Vector4f projection_params(tan_half_fovy * aspect, tan_half_fovy, culling.mFovy,
                                           0.0f);
    block.setData_(block.mGpuAddr, 7, &projection_params, 0, 1);

    // If the view did not move, its matrices can be copied over the previous ones directly.
    if (static_view)
        block.copyPartialTo(&block, 0, 3, 0xb, 0xe, -1, 0);

    // The remaining views share the shadow and light state of the first view.
    if (view_index != 0) {
        agl::UniformBlock& main_block = mContextUBOs.front().mBlock;
        main_block.copyPartialTo(&block, 8, 0xa, 8, 0xa, -1, 0);
        main_block.copyPartialTo(&block, 0xf, 0x19, 0xf, 0x19, -1, 0);

        // The second view is drawn with the second light of the scene.
        if (view_index == 2) {
            const sead::Vector4f light(mSecondaryLightDir.x, mSecondaryLightDir.y,
                                       mSecondaryLightDir.z, mSecondaryLightIntensity);
            block.setData_(block.mGpuAddr, 0x16, &light, 0, 1);
        }
    }

    flushUBO(block);
}

void ShaderContext::calcGpuShaderFrame(f32 timer0, f32 timer1, f32 timer2, f32 timer3) {
    agl::UniformBlock& block = mContextUBOs.front().mBlock;

    const sead::Vector4f timers(timer0, timer1, timer2, timer3);
    block.setData_(block.mGpuAddr, 0xa, &timers, 0, 1);
}

// NON_MATCHING: only codegen differences: the compiler loads the GPU address of the block
// straight into the register of the first uniform write instead of copying it there, which is one
// instruction shorter.
void ShaderContext::calcGpuVisualize(u32 mask_low, u32 mask_high, u32 type_mask, u32 value, u32 min,
                                     u32 center, u32 max, const sead::Matrix34f& matrix) {
    agl::UniformBlock& block = mContextUBOs.front().mBlock;

    setUniform(block, 0x1a, mask_low);
    setUniform(block, 0x1b, mask_high);
    setUniform(block, 0x1c, type_mask);
    setUniform(block, 0x1d, value);
    setUniform(block, 0x1e, static_cast<f32>(min));
    setUniform(block, 0x1f, static_cast<f32>(center));
    setUniform(block, 0x20, static_cast<f32>(max));

    block.setData_(block.mGpuAddr, 0x21, &matrix, 0, 3);
}

// NON_MATCHING: only codegen differences: the compiler computes the masked LOD level before the
// material flag test and multiplies the buffer offset with a different instruction form, which is
// the same number of instructions.
void ShaderContext::loadSceneMaterial(agl::DrawContext* draw_context,
                                      const agl::ShaderLocation& location) const {
    if (mSceneMaterial == nullptr)
        return;

    const auto* model_obj =
        reinterpret_cast<const nn::g3d::ModelObjView*>(mSceneMaterial->getModelObj());
    const auto* material =
        reinterpret_cast<const nn::g3d::MaterialObjData*>(&model_obj->mMaterials[0]);

    const s32 lod = mSceneMaterial->getLodLevel();

    const nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>* buffer = nullptr;
    if ((material->mFlags & 1) != 0) {
        buffer = material->mBufferArray;
        if (buffer != nullptr)
            buffer += lod;
    }

    agl::g3d::ShaderUtilG3D::load(
        draw_context, location,
        *reinterpret_cast<const nn::gfx::TBuffer<nn::gfx::ApiVariationNvn8>*>(buffer),
        material->mBufferSize, lod);
}

void ShaderContext::createContextUBO(agl::UniformBlock* block, sead::Heap* heap) {
    block->startDeclare(0x23, heap);

    block->declare_(agl::UniformBlock::Type_Vec4, 3, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 4, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 4, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 3, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 3, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 4, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 4, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 3, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 6, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 16, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 4, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_IVec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 0x38, 0, 1);
    block->declare_(agl::UniformBlock::Type_U32, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_U32, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_S32, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_S32, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 3, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 16, 0, 1);
}

// NON_MATCHING: only codegen differences: the memory pool of the GPU address temporary used for
// the final flush is loaded and stored before the address computation instead of together with
// the other two fields. The declared layout and the values written to the block are identical.
void ShaderContext::createEnvUBO(agl::UniformBlock* block, sead::Heap* heap) {
    block->startDeclare(0x23, heap);

    // Ambient light colour.
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);

    // Hemisphere light: the sky and ground colours and the per-view direction.
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec3, 1, 0, 1);

    // Primary directional light: the per-view direction, the intensity and the two colours.
    block->declare_(agl::UniformBlock::Type_Vec3, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);

    // Second directional light: the per-view direction and the two colours.
    block->declare_(agl::UniformBlock::Type_Vec3, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);

    // The four fog groups, each five uniforms starting at the index setFogUBO is given.
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec3, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec3, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec3, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec3, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Bool, 1, 0, 1);

    // The hemisphere light vector and the backside directions of the two directional lights.
    block->declare_(agl::UniformBlock::Type_Vec3, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec3, 1, 0, 1);
    block->declare_(agl::UniformBlock::Type_Vec3, 1, 0, 1);

    // The environment struct that the callback fills.
    block->declare_(agl::UniformBlock::Type_Struct, 1, 0x1000, 0x10);

    block->create(heap, 1, 1);
    block->fill(0, 0);

    // The default light setup: a grey ambient light, white diffuse and black specular colours and
    // every light direction pointing up.
    block->setData_(block->mGpuAddr, 0, &sead::Color4f::cGray, 0, 1);

    block->setData_(block->mGpuAddr, 1, &sead::Color4f::cBlack, 0, 1);
    block->setData_(block->mGpuAddr, 2, &sead::Color4f::cBlack, 0, 1);
    block->setData_(block->mGpuAddr, 3, &sead::Vector3f::ey, 0, 1);

    block->setData_(block->mGpuAddr, 4, &sead::Vector3f::ey, 0, 1);
    block->setData_(block->mGpuAddr, 6, &sead::Color4f::cWhite, 0, 1);
    block->setData_(block->mGpuAddr, 7, &sead::Color4f::cBlack, 0, 1);

    block->setData_(block->mGpuAddr, 8, &sead::Vector3f::ey, 0, 1);
    block->setData_(block->mGpuAddr, 9, &sead::Color4f::cBlack, 0, 1);
    block->setData_(block->mGpuAddr, 0xa, &sead::Color4f::cBlack, 0, 1);

    // The hemisphere light vector and the backside directions of the directional lights.
    block->setData_(block->mGpuAddr, 0x1f, &sead::Vector3f::ey, 0, 1);
    block->setData_(block->mGpuAddr, 0x20, &sead::Vector3f::ey, 0, 1);
    block->setData_(block->mGpuAddr, 0x21, &sead::Vector3f::ey, 0, 1);

    // Every fog group starts out without a fog object.
    setFogUBO(nullptr, nullptr, block, 0xb, 0.0f, 0.0f);
    setFogUBO(nullptr, nullptr, block, 0x10, 0.0f, 0.0f);
    setFogUBO(nullptr, nullptr, block, 0x15, 0.0f, 1.0f);
    setFogUBO(nullptr, nullptr, block, 0x1a, 0.0f, 0.0f);

    flushUBO(*block);
}

// NON_MATCHING: only codegen differences: the compiler keeps the temporary colours in different
// stack slots and one value in a register instead of on the stack, so the function is one
// instruction longer. The values written to the environment uniform block are identical.
agl::UniformBlock* ShaderContext::getEnvUBO(const agl::env::EnvObjSetMgr* mgr, int index) const {
    if (index == -1)
        return &ModelSharedResource::instance()->mBlock1;

    EnvUBO* env_ubo = &mEnvUBOs[index];
    if ((env_ubo->mFlags & 1) != 0)
        return &env_ubo->mBlock;

    env_ubo->mFlags |= 1;

    agl::UniformBlock* ubo = &env_ubo->mBlock;
    const agl::env::EnvObjSet* set = getEnvObjSetMgrFields(mgr).mEnvObjSets[index];

    ubo->dcbz(0);

    // Directional light: the per-view direction, the intensity and the diffuse/specular colours.
    {
        agl::env::EnvObj* obj = set->getObject(agl::env::DirectionalLight::sTypeInfo->id, 0);
        const agl::env::DirectionalLight* light =
            sead::DynamicCast<agl::env::DirectionalLight>(obj);
        if (light != nullptr && light->isEnable()) {
            const auto* params = reinterpret_cast<const DirectionalLightFields*>(light);
            const f32 intensity = params->mIntensity.ref();
            const sead::Color4f diffuse = params->mDiffuseColor.ref() * intensity;
            const sead::Color4f specular = params->mSpecularColor.ref() * intensity;
            const sead::Color4f backside = params->mBacksideColor.ref() * intensity;
            (void)backside;

            ubo->setData_(ubo->mGpuAddr, 4, &params->mViewDirections[mAreaIndex], 0, 1);
            ubo->setData_(ubo->mGpuAddr, 0x20, &params->mBacksideDirections[mAreaIndex], 0, 1);
            ubo->setData_(ubo->mGpuAddr, 5, &intensity, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 6, &diffuse, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 7, &specular, 0, 1);
        } else {
            ubo->setData_(ubo->mGpuAddr, 6, &sead::Color4f::cBlack, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 7, &sead::Color4f::cBlack, 0, 1);
        }
    }

    // The second directional light of the set.
    {
        agl::env::EnvObj* obj = set->getObject(agl::env::DirectionalLight::sTypeInfo->id, 1);
        const agl::env::DirectionalLight* light =
            sead::DynamicCast<agl::env::DirectionalLight>(obj);
        if (light != nullptr && light->isEnable()) {
            const auto* params = reinterpret_cast<const DirectionalLightFields*>(light);
            sead::Color4f diffuse;
            sead::Color4f specular;
            const f32 intensity = params->mIntensity.ref();
            diffuse = params->mDiffuseColor.ref() * intensity;
            specular = params->mSpecularColor.ref() * intensity;
            const sead::Color4f backside = params->mBacksideColor.ref() * intensity;
            (void)backside;

            ubo->setData_(ubo->mGpuAddr, 8, &params->mViewDirections[mAreaIndex], 0, 1);
            ubo->setData_(ubo->mGpuAddr, 0x21, &params->mBacksideDirections[mAreaIndex], 0, 1);
            ubo->setData_(ubo->mGpuAddr, 9, &diffuse, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 0xa, &specular, 0, 1);
        } else {
            ubo->setData_(ubo->mGpuAddr, 9, &sead::Color4f::cBlack, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 0xa, &sead::Color4f::cBlack, 0, 1);
        }
    }

    // Ambient light.
    {
        agl::env::EnvObj* obj = set->getObject(agl::env::AmbientLight::sTypeInfo->id, 0);
        const agl::env::AmbientLight* light = sead::DynamicCast<agl::env::AmbientLight>(obj);
        if (light != nullptr && light->isEnable()) {
            const auto* params = reinterpret_cast<const AmbientLightFields*>(light);
            sead::Color4f color;
            color = params->mColor.ref() * params->mIntensity.ref();
            ubo->setData_(ubo->mGpuAddr, 0, &color, 0, 1);
        } else {
            ubo->setData_(ubo->mGpuAddr, 0, &sead::Color4f::cBlack, 0, 1);
        }
    }

    // Hemisphere light: the sky and ground colours, the per-view direction and the light vector.
    {
        agl::env::EnvObj* obj = set->getObject(agl::env::HemisphereLight::sTypeInfo->id, 0);
        const agl::env::HemisphereLight* light = sead::DynamicCast<agl::env::HemisphereLight>(obj);
        if (light != nullptr && light->isEnable()) {
            const auto* params = reinterpret_cast<const HemisphereLightFields*>(light);
            sead::Color4f sky;
            sead::Color4f ground;
            const f32 intensity = params->mIntensity.ref();
            sky = params->mSkyColor.ref() * intensity;
            ground = params->mGroundColor.ref() * intensity;

            ubo->setData_(ubo->mGpuAddr, 1, &sky, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 2, &ground, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 3, &params->mViewDirections[mAreaIndex], 0, 1);
            ubo->setData_(ubo->mGpuAddr, 0x1f, &params->mDirection.ref(), 0, 1);
        } else {
            ubo->setData_(ubo->mGpuAddr, 1, &sead::Color4f::cBlack, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 2, &sead::Color4f::cBlack, 0, 1);
        }
    }

    // The four fog groups are read from the set of the current area, or from the two override sets
    // when the block carries an area override.
    const agl::env::EnvObjSet* set0 = set;
    const agl::env::EnvObjSet* set1 = set;
    f32 blend = 0.0f;
    if (env_ubo->mAreaOverrideIndex0 != -1 && env_ubo->mAreaOverrideIndex1 != -1) {
        const auto& fields = getEnvObjSetMgrFields(mgr);
        set0 = fields.mEnvObjSets[env_ubo->mAreaOverrideIndex0];
        set1 = fields.mEnvObjSets[env_ubo->mAreaOverrideIndex1];
        blend = env_ubo->mAreaOverrideBlend;
    }

    setFogUBO(sead::DynamicCast<agl::env::Fog>(set0->getObject(agl::env::Fog::sTypeInfo->id, 0)),
              sead::DynamicCast<agl::env::Fog>(set1->getObject(agl::env::Fog::sTypeInfo->id, 0)),
              ubo, 0xb, blend, 0.0f);

    setFogUBO(sead::DynamicCast<agl::env::Fog>(set0->getObject(agl::env::Fog::sTypeInfo->id, 1)),
              sead::DynamicCast<agl::env::Fog>(set1->getObject(agl::env::Fog::sTypeInfo->id, 1)),
              ubo, 0x10, blend, 0.0f);

    setFogUBO(sead::DynamicCast<agl::env::Fog>(set0->getObject(agl::env::Fog::sTypeInfo->id, 2)),
              sead::DynamicCast<agl::env::Fog>(set1->getObject(agl::env::Fog::sTypeInfo->id, 2)),
              ubo, 0x15, blend, 1.0f);

    setFogUBO(sead::DynamicCast<agl::env::Fog>(set0->getObject(agl::env::Fog::sTypeInfo->id, 3)),
              sead::DynamicCast<agl::env::Fog>(set1->getObject(agl::env::Fog::sTypeInfo->id, 3)),
              ubo, 0x1a, blend, 0.0f);

    // The environment struct is produced by the callback the block was given.
    if (env_ubo->mEnvStruct != nullptr) {
        CallbackArg arg;
        arg.mArea = mAreaIndex;
        arg.mIndex = index;
        arg.mEnvStruct = env_ubo->mEnvStruct;
        arg.mEnvObjSetMgr = mgr;
        env_ubo->mCallback(arg);

        ubo->setDataStruct_(ubo->mGpuAddr, 0x22, env_ubo->mEnvStruct, 0, 1,
                            env_ubo->mEnvStructSize);
    }

    const agl::GPUMemAddrBase addr(ubo->mMemAddr,
                                   ubo->mViewStride * ubo->mViewIndex * ubo->mStride);
    addr.flushCPUCache(ubo->mSize);

    return ubo;
}

}  // namespace gsys
