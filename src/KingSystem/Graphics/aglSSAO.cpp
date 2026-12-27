#include "KingSystem/Graphics/aglSSAO.h"

#include <gfx/seadViewport.h>
#include <math/seadMathCalcCommon.h>
#include <nvn/nvn_FuncPtrInline.h>
#include "common/aglDrawContext.h"
#include "common/aglGPUMemBlock.h"
#include "common/aglShaderProgram.h"
#include "detail/aglShaderHolder.h"
#include "utility/aglDevTools.h"
#include "utility/aglDynamicTextureAllocator.h"
#include "utility/aglPrimitiveShape.h"
#include "utility/aglPrimitiveTexture.h"
#include "utility/aglTextureDataInitializerRAW.h"

namespace agl::sdw {

// Both AO shaders can substitute the constant Depth32_1 texture for scene depth.
bool SSAO::sUseFarDepthTexture = false;

namespace {

// These defaults use the startup meter scale. The far distance is scaled per instance.
const f32 cRadius = utl::DevTools::calcScale(0.05f);
const f32 cDistanceAttenuation = utl::DevTools::calcScale(1.0f);
const f32 cAlchemyRadius = utl::DevTools::calcScale(3.0f);
const f32 cAlchemyMaxRadius = utl::DevTools::calcScale(0.05f);

void setDepthFilter(TextureSampler& sampler, u8 mip_filter) {
    sampler.mSamplerObject.mMagFilter = 1;
    sampler.mSamplerObject.mMinFilter = 1;
    sampler.mSamplerObject.mMipFilter = mip_filter;
    sampler.setDirtyFlag(4);
}

void setLodRange(TextureSampler& sampler, f32 min, f32 max) {
    sampler.mSamplerObject.mLodClampMin = min;
    sampler.mSamplerObject.mLodClampMax = max;
    sampler.mSamplerObject.mLodBias = 0.0f;
    sampler.setDirtyFlag(8);
}

inline void drawQuadTriangle(DrawContext* draw_context) {
    const auto& stream = utl::PrimitiveShape::instance()->getQuadTriangleIdxStream(
        utl::PrimitiveShape::DrawType::Solid);
    const u32 count = stream.getNumIndices();
    if (count == 0)
        return;
    const auto primitive = stream.getDrawPrimitive();
    NVNcommandBuffer* commands = draw_context->getCommandBuffer()->ToData()->pNvnCommandBuffer;
    const NVNbufferAddress address = nvnBufferGetAddress(stream.getBufferObj());
    nvnCommandBufferDrawElements(commands, primitive, static_cast<NVNindexType>(stream.getFormat()),
                                 count, address);
}

}  // namespace

// NON_MATCHING: The four startup defaults share a base address here, and the compiler
// reuses different components of the zero vector while clearing the sample pairs.
SSAO::SSAO()
    : IParameterIO("aglssao", 0), mCenterWeight(0.0f), mDepthMipLevel(0), mMaskMipLevel(3),
      mUseDepthMask(false), mParamObj(*this), mIsEnable(true, "is_enable", "有効", &mParamObj),
      mSsaoType(0, "ssao_type", "SSAOの種類", &mParamObj),
      mAoFar(utl::DevTools::calcScale(200.0f), "ao_far", "AOの半径が0になる距離", &mParamObj),
      mRadius(cRadius, "radius", "半径", &mParamObj),
      mDistanceAttenuation(cDistanceAttenuation, "dist_attn", "遮蔽計算が影響する最大距離",
                           &mParamObj),
      mDensity(1.0f, "density", "濃さ調整", &mParamObj),
      mVariableDistanceMin(8.0f, "variable_dist_min", "半径限界距離", &mParamObj),
      mDepthOffset(0.0001f, "depth_offset", "基準深度オフセット", "Min=0", &mParamObj),
      mSamplePairNum(3, "sample_pair_num", "サンプルペアの数", "Min=1", &mParamObj),
      mAlchemyRadius(cAlchemyRadius, "alchemy_radius", "半径", &mParamObj),
      mAlchemyMaxRadius(cAlchemyMaxRadius, "alchemy_max_radius", "最大半径", &mParamObj),
      mAlchemyBias(0.12f, "alchemy_bias", "バイアス", &mParamObj),
      mAlchemyDetectionIntensity(1.0f, "alchemy_detection_intensity", "AO検出強度", &mParamObj),
      mAlchemyDensity(0.6f, "alchemy_density", "濃さ調整", &mParamObj),
      mAlchemySamplePairNum(5, "alchemy_sample_pair_num", "サンプルペアの数", "Min=1", &mParamObj),
      mBlurNum(1, "blur_num", "ぼかし回数", "Min=0", &mParamObj),
      mMipBlurNum(0, "mip_blur_num", "縮小ぼかし回数", "Min=0", &mParamObj) {
    addObj(&mParamObj, "ssao");
    for (auto& sample : mSamplePairs)
        sample = sead::Vector4f::zero;
}

SSAO::~SSAO() {
    mViews.freeBuffer();
    if (mRotateTextureMemory.isValid())
        mRotateTextureMemory.deleteGPUMemBlock();
    mDebugTexturePage.cleanUp();
}

void SSAO::initialize(s32 view_count, sead::Heap* heap) {
    mViews.tryAllocBuffer(view_count, heap, 8);
    mRotateTexture.initialize_(TextureType::cTextureType_2D,
                               TextureFormat::cTextureFormat_R8_G8_uNorm, 4, 4, 1, 1,
                               TextureAttribute{}, MultiSampleType{}, true);
    const s32 alignment = mRotateTexture.getAlignment();
    const u32 size = mRotateTexture.getStorageSize();
    auto* block = new (heap, 8) GPUMemBlock<u8>;
    block->allocBuffer_(size, heap, alignment, MemoryAttribute::CpuCached);
    mRotateTextureMemory = GPUMemAddrBase(*block, 0);
    initRotateTexture_(false);
    initSphereVolume_(128, false);
    mDebugTexturePage.setUp(view_count, "SSAO", heap);
}

void SSAO::release(s32 view_index) {
    auto& view = mViews[view_index];
    if (view.mAoTexture) {
        utl::DynamicTextureAllocator::instance()->free(view.mAoTexture);
        view.mAoTexture = nullptr;
    }
}

void SSAO::postRead_() {
    initRotateTexture_(false);
    initSphereVolume_(128, false);
}

// NON_MATCHING: The two channels are stored separately rather than packed into one texel
// store. The compiler also allocates different temporaries for the upload addresses.
void SSAO::initRotateTexture_(bool) {
    // Opposite offsets form a sample pair, so the sixteen rotations span half a turn.
    static constexpr s32 order[16] = {11, 2, 13, 9, 4, 7, 5, 0, 10, 12, 6, 1, 15, 14, 8, 3};
    constexpr u32 angle_step = 0x80000000u / 16;
    auto* pixels = mRotateTextureMemory.getAlignmentAddress();
    for (s32 y = 0; y < 4; ++y) {
        for (s32 x = 0; x < 4; ++x) {
            const s32 index = (y * 4 + x + 1) % 16;
            f32 sin, cos;
            sead::Mathf::sinCosIdx(&sin, &cos, order[index] * angle_step);
            *pixels++ = u8((cos + 1.0f) * 0.5f * 255.0f);
            *pixels++ = u8((sin + 1.0f) * 0.5f * 255.0f);
        }
    }

    mRotateTexture.initialize_(TextureType::cTextureType_2D,
                               TextureFormat::cTextureFormat_R8_G8_uNorm, 4, 4, 1, 1,
                               TextureAttribute{}, MultiSampleType{}, true);
    mRotateTexture.setDebugLabel("agl::sdw::SSAO");
    mRotateTexture.setImagePtr(mRotateTextureMemory.getVoidAddr(), 0);
    TextureDataInitializerRAW::copyTileImage(&mRotateTexture, mRotateTextureMemory.getVoidAddr(),
                                             0);
    mRotateSampler.applyTextureData(mRotateTexture);
    auto& sampler = mRotateSampler.mSamplerObject;
    sampler.mMagFilter = 0;
    sampler.mMinFilter = 0;
    sampler.mMipFilter = 0;
    mRotateSampler.setDirtyFlag(4);
    sampler.mWrapModeS = NVN_WRAP_MODE_REPEAT;
    sampler.mWrapModeT = NVN_WRAP_MODE_REPEAT;
    sampler.mWrapModeR = NVN_WRAP_MODE_REPEAT;
    mRotateSampler.setDirtyFlag(2);
}

// NON_MATCHING: The sample count is widened, and the compiler groups the paired offset
// stores and allocates the integration loop temporaries differently.
void SSAO::initSphereVolume_(s32 resolution, bool) {
    const s32 pairs = sead::Mathi::min(mSamplePairNum.ref(), cMaxSamplePairs);
    mSamplePairNum = pairs;

    // Sample the center and both ends of each diameter. The shader reflects the first
    // offset in each pair to reconstruct the other end.
    constexpr s32 max_samples = cMaxSamplePairs * 2 + 1;
    sead::Vector2f offsets[max_samples];
    f32 volumes[max_samples];
    offsets[0].set(0.0f, 0.0f);
    volumes[0] = 0.0f;
    for (s32 i = 0; i < pairs; ++i) {
        const f32 radius = (1.0f / (static_cast<f32>(pairs) + 1.0f)) * (static_cast<f32>(i) + 1.2f);
        const f32 angle = static_cast<f32>(i) * sead::Mathf::pi() / static_cast<f32>(pairs) + 0.1f;
        const f32 x = radius * sead::Mathf::cos(angle);
        const f32 y = radius * sead::Mathf::sin(angle);
        offsets[2 * i + 1].set(x, y);
        offsets[2 * i + 2].set(-x, -y);
        volumes[2 * i + 1] = 0.0f;
        volumes[2 * i + 2] = 0.0f;
    }

    // Integrate the unit sphere by assigning each column to its closest sample.
    const s64 num_samples = 2LL * pairs + 1;
    f32 total = 0.0f;
    if (resolution > 0) {
        const s32 half = resolution / 2;
        const f32 step = 2.0f / static_cast<f32>(resolution);
        const f32 area = (2.0f * step) / static_cast<f32>(resolution);
        for (s32 y = 0; y < resolution; ++y) {
            const f32 py = static_cast<f32>(y - half) / static_cast<f32>(half);
            for (s32 x = 0; x < resolution; ++x) {
                const f32 px = static_cast<f32>(x - half) / static_cast<f32>(half);
                const sead::Vector2f point(px, py);
                const f32 distance_sq = point.squaredLength();
                if (distance_sq > 1.0f)
                    continue;
                s32 closest = 0;
                f32 best = (point - offsets[0]).squaredLength();
                for (s32 i = 1; i < num_samples; ++i) {
                    const f32 distance = (point - offsets[i]).squaredLength();
                    if (best > distance) {
                        best = distance;
                        closest = i;
                    }
                }
                const f32 volume = area * (2.0f * sead::Mathf::sqrt(1.0f - distance_sq));
                volumes[closest] += volume;
                total += volume;
            }
        }
    }
    for (s32 i = 0; i < num_samples; ++i)
        volumes[i] /= total;

    mCenterWeight = volumes[0];
    for (s32 i = 0; i < pairs; ++i) {
        const auto& offset = offsets[2 * i + 1];
        const f32 thickness = 2.0f * sead::Mathf::sqrt(1.0f - offset.squaredLength());
        mSamplePairs[i].set(offset.x, offset.y, thickness, volumes[2 * i + 1]);
        mSampleThickness[i] = thickness;
    }
}

// NON_MATCHING: The mip dimensions spill to the stack and are converted later when
// selecting the physical bounds of each render target.
void SSAO::drawReduceDepth_(DrawContext* draw_context, s32 view_index,
                            const TextureData& depth) const {
    s32 width = sead::Mathi::max(depth.getWidth(), 1);
    s32 height = sead::Mathi::max(depth.getMinHeight_(), depth.getHeight());
    auto& view = mViews[view_index];
    auto& sampler = view.mReducedDepthSampler;
    const u32 mip_count =
        u32(sead::Mathi::max(mDepthMipLevel, mUseDepthMask ? mMaskMipLevel : 0)) + 1;
    if (!mUseDepthMask && mip_count < 2) {
        sampler.applyTextureData(depth);
        setDepthFilter(sampler, 0);
        setLodRange(sampler, 0.0f, 1.0f);
        return;
    }

    using AllocateType = utl::DynamicTextureAllocator::AllocateType;
    view.mReducedDepthTexture = utl::DynamicTextureAllocator::instance()->alloc(
        draw_context, "ssao_reduced_depth", depth.getTextureFormat(), width, height, mip_count,
        nullptr, static_cast<AllocateType>(1), true, false);
    const s32 levels = view.mReducedDepthTexture->getMipLevelNum();
    auto* program = detail::ShaderHolder::instance()->getShaderProgram(109)->getVariation(0);
    program->activate(draw_context, true);
    sampler.applyTextureData(*view.mReducedDepthTexture);
    setDepthFilter(sampler, 2);

    auto& target = view.mReducedDepthTarget;
    auto& buffer = view.mReducedDepthBuffer;
    for (s32 mip = 0; mip < levels; ++mip) {
        setLodRange(sampler, mip, mip);
        target.setMipLevel(mip);
        target.applyTextureData(*view.mReducedDepthTexture);
        const sead::Vector2f size(width, height);
        buffer.setPhysicalArea(0.0f, 0.0f, size.x, size.y);
        buffer.setVirtualSize(size);
        buffer.setRenderTargetColor(0, &target);
        sead::Viewport viewport(buffer);
        viewport.apply(draw_context, buffer);
        buffer.bind(draw_context);
        auto& source = mip == 0 ? view.mDepthSampler : sampler;
        source.activate(draw_context, program->getSamplerLocation(0), -1, false);
        drawQuadTriangle(draw_context);
        width >>= 1;
        height >>= 1;
    }
    setLodRange(sampler, 0.0f, s32(u32(mDepthMipLevel) + 1));

    if (!mUseDepthMask)
        return;

    auto* mask_program = detail::ShaderHolder::instance()->getShaderProgram(110);
    mask_program->activate(draw_context, true);
    // The mask reuses the last level's target, viewport and physical dimensions.
    const auto& area = buffer.getPhysicalArea();
    view.mMaskTexture = utl::DynamicTextureAllocator::instance()->alloc(
        draw_context, "ssao_mask", TextureFormat::cTextureFormat_R8_uNorm, s32(area.getSizeX()),
        s32(area.getSizeY()), 1, nullptr, static_cast<AllocateType>(1), true, false);
    target.applyTextureData(*view.mMaskTexture, 0, 0);
    sampler.activate(draw_context, mask_program->getSamplerLocation(0), -1, false);
    buffer.bind(draw_context);
    drawQuadTriangle(draw_context);
    view.mMaskSampler.applyTextureData(*view.mMaskTexture);
}

// NON_MATCHING: The shared depth selector uses a different address load, and the six
// uniform lookups and vector stores are scheduled differently.
void SSAO::drawAlchemyAO_(DrawContext* draw_context, s32 view_index, s32 width, s32 height,
                          f32 near, f32 far, f32 half_fovy, f32 aspect,
                          bool has_depth_target) const {
    const auto& view = mViews[view_index];
    const f32 near_half_height = sead::Mathf::tan(half_fovy) * near;
    const f32 projection_slope = near_half_height / near;
    const s32 pairs = sead::Mathi::min(mAlchemySamplePairNum.ref(), 16);
    const s32 variation = pairs > 0 ? 2 * (pairs - 1) : 0;
    auto* program =
        detail::ShaderHolder::instance()->getShaderProgram(111)->getVariation(variation);
    program->activate(draw_context, true);
    const auto* depth = sUseFarDepthTexture ?
                            utl::PrimitiveTexture::instance()->getTextureSampler(22) :
                            &view.mReducedDepthSampler;
    depth->activate(draw_context, program->getSamplerLocation(0), -1, false);

    const f32 half_height = projection_slope * far;
    const f32 half_width = half_height * aspect;
    f32 ao_far = 1.0f;
    if (has_depth_target) {
        const f32 depth_limit = (1.0f - near / mAoFar.ref()) / (1.0f - near / far);
        ao_far = sead::Mathf::clamp(depth_limit, 0.0f, 1.0f);
    }

    const auto set_uniform = [&](s32 index, const sead::Vector4f& value) {
        auto* uniform = program->getUniform(index);
        if (uniform->isValid())
            uniform->setUniformNVN(draw_context, 4, &value);
    };
    set_uniform(0, {near, far, far - near, 0.0f});
    set_uniform(1, {half_width, half_height, near / far, (far - near) / far});
    set_uniform(2, {2.0f * half_width, 2.0f * half_height, 0.0f, 0.0f});
    const f32 width_f = width;
    const f32 height_f = height;
    set_uniform(3, {width_f, height_f, 1.0f / width_f, 1.0f / height_f});
    const f32 scale = width_f / 1280.0f;
    const f32 radius = mAlchemyRadius.ref();
    set_uniform(4, {scale * radius, scale * (scale * (radius * radius)), mAlchemyBias.ref(),
                    mAlchemyDensity.ref()});
    set_uniform(5,
                {scale * mAlchemyMaxRadius.ref(), ao_far, mAlchemyDetectionIntensity.ref(), 0.0f});
    drawQuadTriangle(draw_context);
}

void SSAO::Parameter::postRead_() {
    mSSAO->postRead_();
}

SSAO::Context::Context() {
    mRenderBuffer.setRenderTargetColor(0, &mRenderTarget);
    mRenderBuffer.setRenderTargetDepth(nullptr);

    mOcclusionSampler.mSamplerObject.mMagFilter = 0;
    mOcclusionSampler.mSamplerObject.mMinFilter = 0;
    mOcclusionSampler.mSamplerObject.mMipFilter = 0;
    mOcclusionSampler.setDirtyFlag(4);
}

SSAO::Context::~Context() {
    if (mAoTexture != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(mAoTexture);
        mAoTexture = nullptr;
    }
}

// NON_MATCHING: the bound box limits are lowered to conditional selects on the integer sizes here
// and to floating-point conditional selects in the original, and the temporaries are allocated
// differently. The calls, their arguments and the write order are identical.
void SSAO::Context::allocTexture(agl::DrawContext* draw_context, agl::TextureFormat format,
                                 int width, int height, int depth, bool) {
    const f32 width_f = width;
    const f32 height_f = height;

    mRenderBuffer.setVirtualSize(sead::Vector2f(width_f, height_f));
    mRenderBuffer.setPhysicalArea(0.0f, 0.0f, width_f, height_f);

    mDepthSampler.mSamplerObject.mMagFilter = 1;
    mDepthSampler.mSamplerObject.mMinFilter = 1;
    mDepthSampler.mSamplerObject.mMipFilter = 0;
    mDepthSampler.setDirtyFlag(4);

    agl::utl::DynamicTextureAllocator* allocator = agl::utl::DynamicTextureAllocator::instance();
    using AllocateType = agl::utl::DynamicTextureAllocator::AllocateType;

    if (mAoTexture != nullptr)
        allocator->free(mAoTexture);

    mAoTexture =
        allocator->alloc(draw_context, sead::SafeString("ao_buffer"), format, width, height, depth,
                         nullptr, static_cast<AllocateType>(0), true, false);

    if (mSsaoTexture == nullptr) {
        mSsaoTexture =
            allocator->alloc(draw_context, sead::SafeString("ssao_ao"), format, width, height, 1,
                             nullptr, static_cast<AllocateType>(1), true, false);
    }
}

}  // namespace agl::sdw
