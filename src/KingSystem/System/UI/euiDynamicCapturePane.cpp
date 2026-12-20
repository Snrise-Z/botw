#include "KingSystem/System/UI/euiDynamicCapturePane.h"

#include <common/aglDrawContext.h>
#include <common/aglTextureData.h>
#include <cstring>
#include <g3d/aglTextureDataInitializerG3D.h>
#include <gfx/seadFrameBuffer.h>
#include <gfx/seadGraphicsContext.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <lyr/aglRenderDisplay.h>
#include <math/seadMatrix.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_ResTexture.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include <prim/seadSafeString.h>
#include <utility/aglDynamicTextureAllocator.h>
#include <utility/aglImageFilter2D.h>

#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Graphics/aglRenderer.h"
#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/System/UI/euiCapturePane.h"
#include "KingSystem/System/UI/euiDrawInfoEx.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMultiFilterMaterial.h"
#include "KingSystem/System/UI/euiNwAllocator.h"
#include "KingSystem/System/UI/ui2dBuildArgSet.h"
#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"

// Defined in the translation unit that queries it so that the guarded initialisation of the type
// information object is emitted here, as in the original.
namespace nn::ui2d {

const nn::font::detail::RuntimeTypeInfo* TextureInfo::GetRuntimeTypeInfoStatic() {
    static const nn::font::detail::RuntimeTypeInfo s_ParentTypeInfo(nullptr);
    static const nn::font::detail::RuntimeTypeInfo s_TypeInfo(&s_ParentTypeInfo);
    return &s_TypeInfo;
}

}  // namespace nn::ui2d

namespace eui {

// NON_MATCHING: the compiler schedules the texture info's sentinel and vtable-pointer stores in a
// different order than the original; the stores, the calls and the control flow are identical.
DynamicCapturePane::DynamicCapturePane(const nn::ui2d::ResPane* res,
                                       const nn::ui2d::BuildArgSet& args)
    : nn::ui2d::Pane(res, args), m_Link(), mCaptureFlags(0), mClearColor(nullptr),
      mMultiFilter(nullptr), mTextureData(nullptr), mRenderBuffer(), mRenderTargetColor() {
    initialize_(static_cast<LayoutEx*>(args.mLayout));
}

void DynamicCapturePane::initialize_(LayoutEx* layout) {
    sead::Heap* heap = GetNwAllocatorHeap();
    SetVisible(true);

    mClearColor = CapturePane::setupClearColor_(heap, this, layout, &mCaptureFlags);

    const nn::ui2d::ResExtUserData* on = FindExtUserDataByName("DynamicCaptureOn");
    if (on != nullptr && sead::SafeString(on->getData()) == sead::SafeString("R10G10B10A2"))
        mCaptureFlags.set(CapturePane::Flag_OutputFormatR10G10B10A2);

    CapturePane::setupCaptureOutputAlpha255_(this, &mCaptureFlags);
    CapturePane::setupCaptureOriginalSize_(this, &mCaptureFlags);

    mMultiFilter = InitializeMultiFilter(heap, *this, layout);
    if (mMultiFilter != nullptr)
        mMultiFilter->setUseTextureAlpha(true);

    mRenderBuffer.setRenderTargetColor(0, &mRenderTargetColor);

    memcpy(&mMtx, &sead::Matrix34<float>::ident, sizeof(mMtx));
    SetUserGlobalMatrix(true);
}

// NON_MATCHING: the same members are stored the same way and the same calls are made; the
// compiler only schedules the member stores in a different order. The size matches the original.
DynamicCapturePane::DynamicCapturePane(const DynamicCapturePane& other, LayoutEx* layout)
    : nn::ui2d::Pane(other), m_Link(), mCaptureFlags(0), mClearColor(nullptr),
      mMultiFilter(nullptr), mTextureData(nullptr), mRenderBuffer(), mRenderTargetColor() {
    initialize_(layout);
}

DynamicCapturePane::~DynamicCapturePane() {
    if (mClearColor) {
        delete mClearColor;
        mClearColor = nullptr;
    }
}

// NON_MATCHING: codegen only. The device projection matrix is copied through a library memcpy call
// instead of being loaded and stored as one block; the calls, expressions and results are
// identical.
void DynamicCapturePane::Calculate(nn::ui2d::DrawInfo& draw_info,
                                   nn::ui2d::Pane::CalculateContext& context, bool arg) {
    if (!IsVisible() || GetAlpha() == 0)
        return;

    const bool force_calculate = context.mForceCalculate;
    context.mForceCalculate = false;

    const nn::util::neon::MatrixColumnMajor4x4fType saved_projection = draw_info.mProjectionMtx;
    {
        // The pane is calculated with its own projection instead of the layout's.
        const nn::ui2d::Size& size = GetSize();
        const f32 half_width = size.width * 0.5f;
        const f32 half_height = size.height * 0.5f;
        sead::OrthoProjection projection(0.0f, 300.0f, half_height, -half_height, -half_width,
                                         half_width);
        const nn::util::neon::MatrixColumnMajor4x4fType projection_mtx =
            reinterpret_cast<const nn::util::neon::MatrixColumnMajor4x4fType&>(
                projection.getDeviceProjectionMatrix());
        draw_info.SetProjectionMtx(projection_mtx);

        nn::ui2d::Pane::Calculate(draw_info, context, arg);

        draw_info.SetProjectionMtx(saved_projection);
    }
    context.mForceCalculate = force_calculate;
}

// NON_MATCHING: register allocation and instruction scheduling only; the scaled capture size ends
// up in the opposite float registers and the independent virtual-size/physical-area stores are
// ordered differently. The same texture, render target, draw calls and draw_info stores are
// emitted, and the size matches the original.
void DynamicCapturePane::Draw(nn::ui2d::DrawInfo& draw_info,
                              nn::gfx::CommandBuffer& command_buffer) {
    DrawInfoEx& draw_info_ex = static_cast<DrawInfoEx&>(draw_info);
    if (draw_info_ex.mIsCapturing)
        return;
    if (!IsVisible() || GetAlpha() == 0)
        return;

    const DrawInfoEx::RenderBufferInfo* info = draw_info_ex.mRenderBufferInfo;
    if (info == nullptr)
        return;

    mTextureData =
        CapturePane::drawCapture_(this, draw_info, &mCaptureFlags, mMultiFilter, &mRenderBuffer,
                                  &mRenderTargetColor, mClearColor, command_buffer);

    const nn::ui2d::ResExtUserData* scale_data = FindExtUserDataByName("CaptureScale");
    if (scale_data != nullptr) {
        const f32 scale = *reinterpret_cast<const f32*>(scale_data->getData());
        const f32 width = scale * GetSize().width;
        const f32 height = scale * GetSize().height;

        const auto* capture_texture = static_cast<const agl::TextureDataAccessor*>(mTextureData);
        // The library model leaves the allocate type unnamed; the original passes zero.
        agl::TextureData* texture = agl::utl::DynamicTextureAllocator::instance()->alloc(
            info->mDrawContext, mTextureData->getDebugLabel(),
            static_cast<agl::TextureFormat>(capture_texture->mTextureFormat),
            static_cast<u32>(width), static_cast<u32>(height), 1, nullptr,
            static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);

        mRenderTargetColor.applyTextureData(*texture);
        mRenderBuffer.setVirtualSize(sead::Vector2f(width, height));
        mRenderBuffer.setPhysicalArea(sead::BoundBox2f(0.0f, 0.0f, width, height));
        mRenderBuffer.bind(info->mDrawContext);

        sead::GraphicsContext graphics_context;
        graphics_context.setBlendEnable(0, false);
        graphics_context.setDepthTestEnable(false);
        graphics_context.apply(info->mDrawContext);

        agl::TextureSampler sampler(*mTextureData);
        sead::Viewport viewport(mRenderBuffer);
        viewport.apply(info->mDrawContext, mRenderBuffer);
        agl::utl::ImageFilter2D::drawTextureQuadTriangle(info->mDrawContext, sampler);

        mRenderTargetColor.invalidateGPUCache(info->mDrawContext);

        freeDynamicTexture();
        mTextureData = texture;
    }

    if (mCaptureFlags & CapturePane::Flag_OutputAlphaMax) {
        // The capture is fully opaque, so the alpha channel samples a constant one.
        const agl::detail::CompSel& comp_sel =
            static_cast<const agl::TextureDataAccessor*>(mTextureData)->mSurface.mCompSel;
        mTextureData->setCompSel(static_cast<agl::TextureCompSel>(comp_sel.mCompSel0),
                                 static_cast<agl::TextureCompSel>(comp_sel.mCompSel1),
                                 static_cast<agl::TextureCompSel>(comp_sel.mCompSel2),
                                 agl::TextureCompSel::cTextureCompSel_One);
    }

    SetupTextureInfoByAglTextureData(&mTextureInfo, *mTextureData, nullptr);

    draw_info_ex.mDynamicCapturePanes.push_back(*this);
    DrawInfoEx::applyRenderBufferInfo(info);
    draw_info.mProgramDirty = true;
}

void DynamicCapturePane::freeDynamicTexture() {
    if (mMultiFilter && mMultiFilter->mDrawContext.mResultTexture)
        mMultiFilter->freeResultTexture();
    else
        agl::utl::DynamicTextureAllocator::instance()->free(mTextureData);

    mTextureData = nullptr;
}

// NON_MATCHING: the pane size is loaded once instead of once per branch and the floating-point
// multiplies use the opposite operand order; the computed values are identical.
void DynamicCapturePane::applyTextureInfoToMaterialForCalculate(nn::ui2d::Pane* pane,
                                                                const nn::ui2d::Size& size,
                                                                s32 material_index) {
    f32 width = GetSize().width;
    f32 height = GetSize().height;

    if (mCaptureFlags & CapturePane::Flag_OriginalSize) {
        agl::lyr::Renderer* renderer = agl::lyr::Renderer::instance();
        if (renderer) {
            const sead::BoundBox2f& area =
                renderer->getRenderDisplay(0)->getRenderBuffer()->getPhysicalArea();
            width = area.getSizeX() * width / size.width;
            height = area.getSizeY() * height / size.height;
        }
    }

    mTextureInfo.mTexture = reinterpret_cast<nn::ui2d::ResourceTextureInfo*>(-1);
    mTextureInfo.mTextureInfoData.mWidth = static_cast<u16>(width);
    mTextureInfo.mTextureInfoData.mHeight = static_cast<u16>(height);

    ApplyTextureInfoToMaterial(pane, mTextureInfo, material_index);
}

void ApplyTextureInfoToMaterial(nn::ui2d::Pane* pane, const nn::ui2d::TextureInfo& info,
                                s32 material_index) {
    const u8 count = static_cast<u8>(pane->GetMaterialCount());
    for (u32 i = 0; i < count; ++i) {
        auto* material = reinterpret_cast<MultiFilterMaterial*>(pane->GetMaterial(i));
        if (material_index < static_cast<s32>(material->mTexMapCounts & 0x3))
            material->mTexMap[material_index].mTexture = const_cast<nn::ui2d::TextureInfo*>(&info);
    }
}

// NON_MATCHING: codegen only. The guarded type-information initialisation and the arithmetic are
// scheduled differently and use different addressing; the same values are stored.
bool SetupTextureInfoByAglTextureData(nn::ui2d::TextureInfo* info, const agl::TextureData& texture,
                                      const agl::TextureCompSel*) {
    const auto& accessor = static_cast<const agl::TextureDataAccessor&>(texture);

    const u16 width = accessor.mSurface.mWidth > 1 ? accessor.mSurface.mWidth : 1;
    const s32 min_height = accessor.getMinHeight_();
    const u16 height = min_height > accessor.mSurface.mHeight ? static_cast<u16>(min_height) :
                                                                accessor.mSurface.mHeight;

    if (nn::ui2d::DynamicCastMaybe<nn::ui2d::TextureInfo*>(info) != nullptr) {
        info->mTextureInfoData.mWidth = width;
        info->mTextureInfoData.mHeight = height;
    }

    accessor.mTexture.setReference_();
    info->mTexture =
        reinterpret_cast<nn::ui2d::ResourceTextureInfo*>(static_cast<u64>(accessor.mImageByteSize));
    return true;
}

bool SetupAglTextureDataByTextureInfo(agl::TextureData* texture_data,
                                      const nn::ui2d::TextureInfo& info) {
    if (info.GetResTexture() == nullptr)
        return false;

    nn::gfx::ResTexture* res_texture = info.mTextureInfoData.mResTexture;
    res_texture->ToData().userDescriptorSlot.value = reinterpret_cast<u64>(info.mTexture);
    agl::g3d::TextureDataInitializerG3D::initialize(texture_data, *res_texture);
    return true;
}

}  // namespace eui
