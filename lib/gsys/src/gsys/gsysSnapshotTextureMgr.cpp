#include <gsys/gsysSnapshotTextureMgr.h>

#include <common/aglDrawContext.h>
#include <common/aglTextureData.h>
#include <gfx/seadGraphics.h>
#include <gfx/seadGraphicsContext.h>
#include <gfx/seadViewport.h>
#include <math/seadMathCalcCommon.h>
#include <utility/aglDynamicTextureAllocator.h>
#include <utility/aglImageFilter2D.h>

#include "KingSystem/Graphics/aglTextureDataAccessor.h"

#include <gsys/gsysModelRenderContext.h>
#include <gsys/gsysModelRenderQueue.h>
#include <gsys/gsysSnapshotTexture.h>

namespace gsys {

// NON_MATCHING: the compiler expands the implicit default constructor of the repository's
// partial agl::env::EnvObjMgr model (base construction plus a vtable store) inline instead of
// calling it, which makes this constructor 16 bytes larger. The constructed objects are identical.
SnapshotTextureMgr::SnapshotTextureMgr() {}

SnapshotTextureMgr::ExpansionColor::~ExpansionColor() = default;

void SnapshotTextureMgr::updateGPU() {
    if (mEnabled) {
        mLightMapMgr.updateGPU();
        mLightMapMgr.updateViewGPU(0, true, mCamera.getMatrix());
    }
}

void SnapshotTextureMgr::entry(SnapshotTexture* texture) {
    texture->initialize();

    SnapshotTextureList* list = &mTextureList;
    sead::ListNode* node = &texture->mListNode0;
    if (texture->mListNodeOwner0) {
        auto* owner = texture->mListNodeOwner0;
        texture->mListNodeOwner0 = nullptr;
        owner->erase(node);
    }
    texture->mListNodeOwner0 = list;
    list->pushBack(node);

    if (texture->mMgr == nullptr) {
        list = &mOwnedList;
        node = &texture->mListNode1;
        if (texture->mListNodeOwner1) {
            auto* owner = texture->mListNodeOwner1;
            texture->mListNodeOwner1 = nullptr;
            owner->erase(node);
        }
        texture->mListNodeOwner1 = list;
        list->pushBack(node);
        texture->mMgr = this;
    }
}

void SnapshotTextureMgr::setUpViewInfo(const SnapshotTexture* texture) {
    const agl::TextureData* texture_data = texture->mTextureData;
    const u32 width = texture_data->getWidth();
    const s32 min_height = texture_data->getMinHeight_();

    if (texture->mUseDirectView) {
        mProjection.setProjectionMatrix(texture->mDirectProjectionMatrix,
                                        sead::Graphics::cDevicePosture_Same);
        mCamera.setMatrix(texture->mDirectViewMatrix);
    } else {
        const u32 height =
            sead::Mathi::max(min_height, static_cast<s32>(texture_data->getHeight()));
        const f32 aspect = static_cast<f32>(sead::Mathu::max(width, 1u)) / static_cast<f32>(height);

        sead::PerspectiveProjection projection;
        projection.set(texture->mNear, texture->mFar, texture->mFovyRad, aspect);
        mProjection.setProjectionMatrix(projection.getProjectionMatrix(),
                                        sead::Graphics::cDevicePosture_Same);
        mCamera.setMatrix(texture->mCamera.getMatrix());
    }

    mCamera.updateViewMatrix();
}

void SnapshotTextureMgr::setRenderQueue(ModelRenderQueue* opaque_queue,
                                        ModelRenderQueue* xlu_queue) {
    mOpaqueQueue = opaque_queue;
    mXluQueue = xlu_queue;
}

// NON_MATCHING: the same instructions are emitted in the same order, but the compiler puts the
// 24-byte GPU memory address temporary passed to setImagePtr at a different stack offset (which
// shifts every other local), keeps the two doubled sizes and the texture allocator in different
// callee-saved registers and schedules a few loads, stores and argument moves differently.
void SnapshotTextureMgr::drawTexture(agl::DrawContext* draw_context,
                                     ModelRenderContext* render_context) {
    if (mEnabled)
        mLightMapMgr.draw(draw_context, 0, true);

    if (mCurrentTexture == nullptr)
        return;
    if (!mCurrentTexture->checkEnableToDraw())
        return;

    const agl::TextureData* texture_data = mCurrentTexture->mTextureData;
    const u32 width = sead::Mathu::max(texture_data->getWidth(), 1u);
    const s32 min_height = texture_data->getMinHeight_();
    const u32 height = sead::Mathi::max(min_height, static_cast<s32>(texture_data->getHeight()));

    // The snapshot is rendered at twice the size of the texture it is taken for.
    const u32 render_height = height * 2;
    const u32 render_width = width * 2;

    agl::utl::DynamicTextureAllocator* allocator = agl::utl::DynamicTextureAllocator::instance();
    const auto allocate_type = static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0);

    agl::TextureData* color =
        allocator->alloc(draw_context, sead::SafeString("SnapshotColor"),
                         agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm, render_width,
                         render_height, 1, nullptr, allocate_type, true, false);
    const agl::TextureData* depth =
        allocator->alloc(draw_context, sead::SafeString("SnapshotDepth"),
                         agl::TextureFormat::cTextureFormat_Depth_32, render_width, render_height,
                         1, nullptr, allocate_type, true, false);
    agl::TextureData* expanded_color =
        allocator->alloc(draw_context, sead::SafeString("SnapshotColorExp"),
                         agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm, render_width,
                         render_height, 1, nullptr, allocate_type, true, false);
    agl::TextureData* compressed_color = nullptr;
    if (mCurrentTexture->mCompressOutput) {
        compressed_color = allocator->alloc(draw_context, sead::SafeString("copy_temp"),
                                            agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm,
                                            width, height, 1, nullptr, allocate_type, true, false);
    }

    mColorTarget.applyTextureData(*color);
    mDepthTarget.applyTextureData(*depth);

    mColorBuffer.setVirtualSize(
        sead::Vector2f(static_cast<f32>(render_width), static_cast<f32>(render_height)));
    mColorBuffer.setPhysicalArea(
        sead::BoundBox2f(sead::Vector2f(width > 0 ? 0.0f : static_cast<f32>(render_width),
                                        height > 0 ? 0.0f : static_cast<f32>(render_height)),
                         sead::Vector2f(width > 0 ? static_cast<f32>(render_width) : 0.0f,
                                        height > 0 ? static_cast<f32>(render_height) : 0.0f)));
    mColorBuffer.setRenderTargetColor(0, &mColorTarget);
    mColorBuffer.setRenderTargetDepth(&mDepthTarget);
    mColorBuffer.bind(draw_context);

    sead::Viewport viewport(mColorBuffer);
    viewport.apply(draw_context, mColorBuffer);
    mColorBuffer.fastClear(draw_context, 0, sead::FrameBuffer::cColor | sead::FrameBuffer::cDepth,
                           mCurrentTexture->mClearColor, 1.0f, 0, viewport, true);

    const auto assign_type = static_cast<ModelEnum::ShaderAssignType>(0);
    render_context->draw(draw_context,
                         ModelRenderContext::DrawArg("Model(SnapShot/Opa+AlphaMask)", *mOpaqueQueue,
                                                     sead::BitFlag<u32>(0x20000000), 0, assign_type,
                                                     2, 0, 0xffff));
    render_context->draw(draw_context,
                         ModelRenderContext::DrawArg("Model(SnapShot/Xlu)", *mXluQueue,
                                                     sead::BitFlag<u32>(0x20000000), 0, assign_type,
                                                     2, 0, 0xffff));
    render_context->draw(draw_context,
                         ModelRenderContext::DrawArg("Model(SnapShot/Opa+AlphaMask/AlphaOnly)",
                                                     *mOpaqueQueue, sead::BitFlag<u32>(0x20000000),
                                                     0, assign_type, 2, 0x100, 0xffff));

    mColorTarget.invalidateGPUCache(draw_context);
    if (expanded_color != nullptr) {
        mExpansionColor.draw(draw_context, expanded_color, color);
        allocator->free(expanded_color);
    }

    // The colour snapshot is reduced to the size of the texture it is taken for.
    agl::TextureSampler sampler(expanded_color != nullptr ? *expanded_color : *color);
    mColorExpansionTarget.applyTextureData(compressed_color != nullptr ? *compressed_color :
                                                                         *texture_data);

    mExpansionBuffer.setVirtualSize(
        sead::Vector2f(static_cast<f32>(width), static_cast<f32>(height)));
    mExpansionBuffer.setPhysicalArea(0.0f, 0.0f, width, height);
    mExpansionBuffer.setRenderTargetColor(0, &mColorExpansionTarget);
    mExpansionBuffer.setRenderTargetDepth(nullptr);
    if (mCurrentTexture->mBindAllTargets)
        mExpansionBuffer.bind_(draw_context, 0xff);
    else
        mExpansionBuffer.bind(draw_context);

    sead::Viewport expansion_viewport(mExpansionBuffer);
    expansion_viewport.apply(draw_context, mExpansionBuffer);

    sead::GraphicsContext context;
    context.setDepthTestEnable(false);
    context.setDepthWriteEnable(false);
    context.setBlendEnable(0, false);
    context.apply(draw_context);

    agl::utl::ImageFilter2D::drawReduce(draw_context, sampler, expansion_viewport,
                                        agl::utl::ImageFilter2D::cReduceScale_1, 1.0f,
                                        sead::Vector2f::zero);
    mColorExpansionTarget.invalidateGPUCache(draw_context);

    if (compressed_color != nullptr) {
        compressed_color->compressToAllHQ(draw_context, texture_data);
        allocator->free(compressed_color);
    }
    allocator->free(color);
    allocator->free(depth);

    mCurrentTexture->mImageTextureData->setImagePtr(
        static_cast<const agl::TextureDataAccessor*>(texture_data)->mImageAddr, 0);

    if (mCurrentTexture->mRetakeAfterDraw) {
        mCurrentTexture->retake();
    } else {
        SnapshotTextureList* list = &mCaptureList;
        sead::ListNode* node = &mCurrentTexture->mListNode0;
        if (mCurrentTexture->mListNodeOwner0) {
            auto* owner = mCurrentTexture->mListNodeOwner0;
            mCurrentTexture->mListNodeOwner0 = nullptr;
            owner->erase(node);
        }
        mCurrentTexture->mListNodeOwner0 = list;
        list->pushBack(node);
    }

    mCurrentTexture->mIsLinked = true;
    mCurrentTexture->mUseDirectView = false;
    mCurrentTexture = nullptr;
}

}  // namespace gsys
