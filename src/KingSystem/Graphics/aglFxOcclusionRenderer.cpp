#include "KingSystem/Graphics/aglFxOcclusionRenderer.h"

#include <cstring>
#include <math/seadMathCalcCommon.h>
#include <nvn/nvn.h>

namespace sead {
// Instantiated in the container library alongside the other graphics context buffers.
extern template bool Buffer<agl::fx::OcclusionRenderer::Context>::tryAllocBuffer(s32, Heap*, s32);
}  // namespace sead

namespace agl::fx {

// NON_MATCHING: the angle and ring count are stored together. The stream's initial count
// and normalization are set after its GPU members are constructed rather than before them.
OcclusionRenderer::OcclusionRenderer() {
    mOcclVtxStream.mNum = 128;
    mOcclVtxStream.mNorm = 0.0f;

    // The clear pass overwrites both targets; the draw pass accumulates the samples.
    mDrawGraphicsContext.setDepthTestEnable(false);
    mDrawGraphicsContext.setDepthWriteEnable(false);
    for (u32 i = 0; i < 2; ++i) {
        mDrawGraphicsContext.setBlendEnable(i, true);
        mDrawGraphicsContext.setBlendFactor(
            i, static_cast<sead::Graphics::BlendFactor>(NVN_BLEND_FUNC_ONE),
            static_cast<sead::Graphics::BlendFactor>(NVN_BLEND_FUNC_ONE));
        mDrawGraphicsContext.setBlendEquation(
            i, static_cast<sead::Graphics::BlendEquation>(NVN_BLEND_EQUATION_ADD));
    }
    mClearGraphicsContext.setDepthTestEnable(false);
    mClearGraphicsContext.setDepthWriteEnable(false);
    mClearGraphicsContext.setBlendEnable(0, false);
    mClearGraphicsContext.setBlendEnable(1, false);
    mClearGraphicsContext.setColorMask(0xff);
}

OcclusionRenderer::~OcclusionRenderer() {
    for (auto& context : mContexts) {
        auto* targets = context.mTargets;
        const s32 num_targets = context.mNum;
        for (s32 i = 0; i != num_targets; ++i) {
            auto& target = targets[i];
            delete target.mTextureData;
            target.mTextureData = nullptr;
            target.mImageMemAddr.deleteGPUMemBlock();
        }
        if (context.mTargets) {
            delete[] context.mTargets;
            context.mTargets = nullptr;
            context.mNum = 0;
        }
    }
    mContexts.freeBuffer();
    mDebugTexturePage.cleanUp();
}

// NON_MATCHING: the compiler reloads the target array at the loop latch instead of the loop
// header and uses a separate stack slot for the image address passed to setImagePtr.
void OcclusionRenderer::initialize(s32 num_context, sead::Heap* heap) {
    mContexts.tryAllocBuffer(num_context, heap);
    for (auto it = mContexts.begin(), end = mContexts.end(); it != end; ++it) {
        auto& context = *it;
        context.mOcclusionPos.set(0.0f, 0.0f, 0.0f);
        context.mSpherePos.set(0.0f, 0.0f, 0.0f);

        auto& block = context.mUniformBlock;
        if (it.getIndex() == 0) {
            block.startDeclare(16, heap);
            block.declare_(UniformBlock::Type_Vec4, 4, 0, 1);
            block.declare_(UniformBlock::Type_Vec4, 3, 0, 1);
            block.declare_(UniformBlock::Type_Vec4, 3, 0, 1);
            block.declare_(UniformBlock::Type_Vec4, 4, 0, 1);
            for (s32 i = 0; i < 12; ++i)
                block.declare_(UniformBlock::Type_Bool, 1, 0, 1);
        } else {
            block.declare(mContexts.front().mUniformBlock);
        }
        block.create(heap, 2, 1);

        auto& depth = context.mSampler.mSamplerObject;
        for (auto& component : depth.mBorderColor)
            component = 1.0f;
        context.mSampler.setDirtyFlag(0x20);
        depth.mWrapModeS = NVN_WRAP_MODE_CLAMP_TO_BORDER;
        depth.mWrapModeT = NVN_WRAP_MODE_CLAMP_TO_BORDER;
        depth.mWrapModeR = NVN_WRAP_MODE_CLAMP_TO_BORDER;
        context.mSampler.setDirtyFlag(2);

        auto& buffer = context.mRenderBuffer;
        buffer.setRenderTargetColorNullAll();
        buffer.setRenderTargetDepth(nullptr);
        if (auto* targets = new (heap, sizeof(void*), std::nothrow) ColorTarget[2]) {
            context.mNum = 2;
            context.mTargets = targets;
        }
        auto* targets = context.mTargets;
        const s32 num_targets = context.mNum;
        for (s32 i = 0; i != num_targets; ++i) {
            auto& target = targets[i];
            target.mTextureData = new (heap) TextureData();
            target.mTextureData->initialize_(
                TextureType::cTextureType_2D, TextureFormat::cTextureFormat_R32_G32_B32_A32_float,
                1, 1, 1, 1, static_cast<TextureAttribute>(1), MultiSampleType{}, true);
            const auto alignment = target.mTextureData->getAlignment();
            const auto size = target.mTextureData->getStorageSize();
            auto* memory = new (heap) GPUMemBlock<u8>;
            memory->allocBuffer_(size, heap, alignment, MemoryAttribute::Default);
            target.mImageMemAddr = GPUMemAddrBase(*memory, 0);
            target.mTextureData->setImagePtr(target.mImageMemAddr.getVoidAddr(), 0);
            const GPUMemAddrBase image(target.mTextureData->getImageAddr());
            std::memset(image.getAlignmentAddress(), 0, target.mTextureData->getStorageSize());
            target.mTextureData->flushCPUCache();

            target.mSampler.applyTextureData(*target.mTextureData);
            auto& sampler = target.mSampler.mSamplerObject;
            sampler.mMagFilter = u8(TextureFilterType::cTextureFilterType_Nearest);
            sampler.mMinFilter = u8(TextureFilterType::cTextureFilterType_Nearest);
            sampler.mMipFilter = u8(TextureFilterType::cTextureFilterType_Linear);
            target.mSampler.setDirtyFlag(4);
            sampler.mWrapModeS = NVN_WRAP_MODE_REPEAT;
            sampler.mWrapModeT = NVN_WRAP_MODE_REPEAT;
            sampler.mWrapModeR = NVN_WRAP_MODE_REPEAT;
            target.mSampler.setDirtyFlag(2);
            target.mRenderTargetColor.applyTextureData(*target.mTextureData);
            buffer.setRenderTargetColor(i, &target.mRenderTargetColor);
        }
        buffer.adjustPhysicalAreaAndVirtualSizeFromColorTarget(0);
        context.mViewport.setByFrameBuffer(buffer);
    }

    // Allocate the full ring first, then build the active subset with the configured spacing.
    constexpr s32 capacity = 256;
    const f32 angle = mAngle * sead::Mathf::pi();
    auto& ring = mOcclVtxStream;
    ring.mNum = capacity;
    ring.mVertexMemBlock.allocBuffer_(capacity * sizeof(OcclVtx), heap, 8,
                                      MemoryAttribute::Default);
    GPUMemAddrBase vertex_addr(ring.mVertexMemBlock, 0);
    ring.mIndexMemBlock.allocBuffer_(capacity * sizeof(u16), heap, 8, MemoryAttribute::Default);
    GPUMemAddrBase index_addr(ring.mIndexMemBlock, 0);
    ring.mVertexAttribute.create(3, heap);
    ring.create(capacity, 8, angle);
    ring.create(mRingNum, mSampleNum, mAngle * sead::Mathf::pi());
    mClearBufVtxStream.initialize(heap);
    mDebugTexturePage.setUp(2, "OcclusionRenderer", heap);
}

void OcclusionRenderer::calc() {
    if (mIsEnable)
        mBlockViewIndex = 1 - mBlockViewIndex;
}

}  // namespace agl::fx
