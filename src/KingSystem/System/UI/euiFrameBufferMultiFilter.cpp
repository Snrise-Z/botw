#include "KingSystem/System/UI/euiFrameBufferMultiFilter.h"

#include <common/aglDrawContext.h>
#include <common/aglRenderBuffer.h>
#include <common/aglTextureData.h>
#include <common/aglTextureEnum.h>
#include <gfx/seadGraphicsContext.h>
#include <gfx/seadViewport.h>
#include <math/seadMathCalcCommon.h>
#include <nn/ui2d/ui2d_LayoutSizeView.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include <nn/ui2d/ui2d_Window.h>
#include <prim/seadSafeString.h>
#include <utility/aglDynamicTextureAllocator.h>
#include <utility/aglImageFilter2D.h>
#include <utility/aglMultiFilter.h>

#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/System/UI/euiDrawInfoEx.h"
#include "KingSystem/System/UI/euiDynamicCapturePane.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiPictureEx.h"
#include "KingSystem/System/UI/euiWindowEx.h"
#include "KingSystem/System/UI/ui2dTexMap.h"

namespace eui {

FrameBufferMultiFilter::FrameBufferMultiFilter()
    : mMultiFilter(nullptr), mRenderBuffer(), mRenderTargetColor(), mCaptureSizeX(0),
      mCaptureSizeY(0), mAlphaCompSel(5), mMaterialIndex(-1) {}

// NON_MATCHING: the original destroys the agl::RenderTargetColor member through its out-of-line
// destructor, which in turn destroys the NVNtexture_ that it inherits from agl::TextureData. The
// agl header does not declare that destructor, so the NVNtexture_ is destroyed in place here
// instead. The result is equivalent; only the immediate operand used to compute the destructor's
// argument differs.
FrameBufferMultiFilter::~FrameBufferMultiFilter() {}

// NON_MATCHING: register allocation and basic block layout only; the same fields are read and
// written and the same calls are made.
void FrameBufferMultiFilter::initialize(sead::Heap* heap, const nn::ui2d::Pane& pane,
                                        LayoutEx* layout) {
    const nn::ui2d::ResExtUserData* use_data = pane.FindExtUserDataByName("FrameBufferUse");
    const auto* use_values = reinterpret_cast<const FrameBufferUseData*>(use_data->getData());
    const s32 material_index = use_values->mMaterialIndex;
    const u16 data_length = use_data->dataLength;

    s32 max_tex_map_count = 0;
    const u8 material_count = static_cast<u8>(pane.GetMaterialCount());
    for (u32 i = 0; i < material_count; ++i) {
        auto* material = reinterpret_cast<const MultiFilterMaterial*>(pane.GetMaterial(i));
        const s32 tex_map_count = static_cast<s32>(material->mTexMapCounts & 3);
        if (tex_map_count > max_tex_map_count)
            max_tex_map_count = tex_map_count;
    }

    if (material_index >= 0 && material_index < max_tex_map_count) {
        mMaterialIndex = static_cast<s8>(material_index);

        if (data_length < 2) {
            mCaptureSizeX = 0;
            mCaptureSizeY = 0;
        } else {
            mCaptureSizeX = static_cast<u16>(use_values->mExtraSizeX << 1);
            if (data_length == 2)
                mCaptureSizeY = 0;
            else
                mCaptureSizeY = static_cast<u16>(use_values->mExtraSizeY << 1);
        }

        mMultiFilter = InitializeMultiFilter(heap, pane, layout);
    }

    mRenderBuffer.setRenderTargetColor(0, &mRenderTargetColor);

    const nn::ui2d::ResExtUserData* alpha_data = pane.FindExtUserDataByName("FrameBufferAlpha");
    if (alpha_data) {
        const s32 alpha = *reinterpret_cast<const s32*>(alpha_data->getData());
        if (alpha == 0xff)
            mAlphaCompSel = 1;
        else if (alpha == 0)
            mAlphaCompSel = 0;
    }
}

// NON_MATCHING: register allocation and instruction scheduling only; the same texture size is
// computed from the pane transform and the source render target, the same texture is allocated,
// applied and filtered, and the same fallback draw and component selection are used.
agl::TextureData* FrameBufferMultiFilter::captureAndFilter(const nn::ui2d::Pane& pane,
                                                           DrawInfoEx& draw_info) {
    const auto* info = draw_info.mRenderBufferInfo;
    if (info == nullptr || mMaterialIndex < 0)
        return nullptr;

    agl::RenderTargetColor* src_target = info->mFrameBuffer->getRenderTargetColor(0);
    src_target->invalidateGPUCache(info->mDrawContext);

    const auto* layout = reinterpret_cast<const nn::ui2d::LayoutSizeView*>(draw_info.mLayout);

    const nn::ui2d::Size& pane_size = pane.GetSize();
    const nn::util::MatrixT4x3fType& pane_mtx = pane.GetMtx();

    // The pane's on-screen extent plus the extra capture border stored in its user data. The
    // extent is scaled to the source render target's resolution to get the texture size.
    const f32 capture_size_x =
        static_cast<f32>(mCaptureSizeX) + sead::Mathf::abs(pane_size.width * pane_mtx.m[0][0]);
    const f32 capture_size_y =
        static_cast<f32>(mCaptureSizeY) + sead::Mathf::abs(pane_size.height * pane_mtx.m[1][1]);

    const auto* src_view = static_cast<const agl::TextureDataAccessor*>(
        static_cast<const agl::TextureData*>(src_target));

    const u32 src_width = sead::Mathu::max(static_cast<u32>(src_view->mSurface.mWidth), 1u);
    const u32 src_height = static_cast<u32>(sead::Mathi::max(
        static_cast<s32>(src_view->getMinHeight_()), static_cast<s32>(src_view->mSurface.mHeight)));

    const f32 texture_width = capture_size_x * static_cast<f32>(src_width) / layout->mWidth;
    const f32 texture_height = capture_size_y * static_cast<f32>(src_height) / layout->mHeight;

    agl::TextureData* texture = agl::utl::DynamicTextureAllocator::instance()->alloc(
        info->mDrawContext, sead::SafeString("FrameBufferMultiFilter"),
        src_view->getTextureFormat(), static_cast<u32>(texture_width),
        static_cast<u32>(texture_height), 1, nullptr,
        static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);

    mRenderTargetColor.applyTextureData(*texture);

    mRenderBuffer.setPhysicalArea(sead::BoundBox2f(0.0f, 0.0f, texture_width, texture_height));
    mRenderBuffer.setVirtualSize(sead::Vector2f(capture_size_x, capture_size_y));
    mRenderBuffer.bind(info->mDrawContext);

    sead::Viewport viewport(mRenderBuffer);
    viewport.apply(info->mDrawContext, mRenderBuffer);

    agl::TextureSampler sampler(*src_target);
    sampler.setCompSel(
        agl::TextureCompSel::cTextureCompSel_R, agl::TextureCompSel::cTextureCompSel_G,
        agl::TextureCompSel::cTextureCompSel_B, agl::TextureCompSel::cTextureCompSel_One);
    sampler.mSamplerObject.mMagFilter = 1;
    sampler.mSamplerObject.mMinFilter = 1;
    sampler.mSamplerObject.mMipFilter = 1;
    sampler.setDirtyFlag(4);
    sampler.mSamplerObject.mWrapModeS = 5;
    sampler.mSamplerObject.mWrapModeT = 5;
    sampler.mSamplerObject.mWrapModeR = 5;
    sampler.setDirtyFlag(2);

    sead::GraphicsContext context;
    context.setBlendEnable(0, false);
    context.setDepthTestEnable(false);
    context.apply(info->mDrawContext);

    const sead::Vector2f tex_coord(capture_size_x / layout->mWidth,
                                   capture_size_y / layout->mHeight);
    const sead::Vector2f tex_scale(pane_mtx.m[0][3] / capture_size_x,
                                   -pane_mtx.m[1][3] / capture_size_y);
    const sead::Vector2f scale(
        capture_size_x /
            static_cast<f32>(sead::Mathu::max(static_cast<u32>(src_view->mSurface.mWidth), 1u)),
        capture_size_y / static_cast<f32>(static_cast<u32>(
                             sead::Mathi::max(static_cast<s32>(src_view->getMinHeight_()),
                                              static_cast<s32>(src_view->mSurface.mHeight)))));
    agl::utl::ImageFilter2D::drawTextureTexCoord(info->mDrawContext, sampler, viewport, tex_coord,
                                                 0.0f, tex_scale, scale, sead::Vector2f::zero);

    mRenderTargetColor.invalidateGPUCache(info->mDrawContext);

    if (texture != nullptr && mMultiFilter != nullptr) {
        mMultiFilter->draw(info->mDrawContext, *texture);
        if (mMultiFilter->mDrawContext.mResultTexture != nullptr)
            agl::utl::DynamicTextureAllocator::instance()->free(texture);
    }

    agl::TextureData* result;
    if (mMultiFilter != nullptr && mMultiFilter->mDrawContext.mResultTexture != nullptr) {
        result = mMultiFilter->mDrawContext.mResultTexture;
    } else {
        mRenderBuffer.drawFlipYGL_(info->mDrawContext, true, false);
        result = texture;
    }

    if (mAlphaCompSel != 5)
        result->setCompSel(agl::TextureCompSel::cTextureCompSel_R,
                           agl::TextureCompSel::cTextureCompSel_G,
                           agl::TextureCompSel::cTextureCompSel_B,
                           static_cast<agl::TextureCompSel>(mAlphaCompSel));

    DrawInfoEx::applyRenderBufferInfo(info);
    draw_info.mProgramDirty = true;

    return result;
}

// NON_MATCHING: only the instruction schedule around the texture coordinate matrix stores
// differs; the values, calls and logic are the same.
void FrameBufferMultiFilter::applyTextureDataToPictureMaterial(PictureEx* picture,
                                                               nn::ui2d::TextureInfo* info,
                                                               const agl::TextureData* texture,
                                                               const DrawInfoEx& draw_info) {
    SetupTextureInfoByAglTextureData(info, *texture, nullptr);

    auto* material = reinterpret_cast<MultiFilterMaterial*>(picture->GetMaterial(0));
    material->mTexMap[mMaterialIndex].mTexture = info;

    // Only a picture whose texture coordinate pattern samples texture coordinate set 4 is scaled.
    if (material->getTexPattern()[mMaterialIndex].mTexCoordIndex != 4)
        return;

    const auto* render_target = draw_info.mRenderBufferInfo->mFrameBuffer->getRenderTargetColor(0);
    const auto* view = static_cast<const agl::TextureDataAccessor*>(
        static_cast<const agl::TextureData*>(render_target));

    const u32 width = sead::Mathu::max(static_cast<u32>(view->mSurface.mWidth), 1u);
    const u32 height = static_cast<u32>(sead::Mathi::max(static_cast<s32>(view->getMinHeight_()),
                                                         static_cast<s32>(view->mSurface.mHeight)));

    const auto* layout = reinterpret_cast<const nn::ui2d::LayoutSizeView*>(draw_info.mLayout);
    if (static_cast<u32>(layout->mWidth) == width && static_cast<u32>(layout->mHeight) == height)
        return;

    material->getTexMatrix()[mMaterialIndex].mScaleX = static_cast<f32>(width) / layout->mWidth;
    material->getTexMatrix()[mMaterialIndex].mScaleY = static_cast<f32>(height) / layout->mHeight;
}

void FrameBufferMultiFilter::applyTextureDataToWindowMaterial(WindowEx* window,
                                                              nn::ui2d::TextureInfo* info,
                                                              const agl::TextureData* texture,
                                                              const DrawInfoEx& draw_info) {
    SetupTextureInfoByAglTextureData(info, *texture, nullptr);

    const u8 material_count = static_cast<u8>(window->GetMaterialCount());
    for (u32 i = 0; i < material_count; ++i) {
        auto* material = reinterpret_cast<MultiFilterMaterial*>(window->GetMaterial(i));
        if (mMaterialIndex < static_cast<s32>(material->mTexMapCounts & 3))
            material->mTexMap[mMaterialIndex].mTexture = info;
    }
}

void FrameBufferMultiFilter::freeResultTexture(const agl::TextureData* texture) {
    if (mMultiFilter != nullptr && mMultiFilter->mDrawContext.mResultTexture != nullptr) {
        mMultiFilter->freeResultTexture();
    } else {
        agl::utl::DynamicTextureAllocator::instance()->free(texture);
    }
}

}  // namespace eui
