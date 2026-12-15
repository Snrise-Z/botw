#include "KingSystem/System/UI/euiDynamicCapturePane.h"

#include <cstring>
#include <g3d/aglTextureDataInitializerG3D.h>
#include <gfx/seadFrameBuffer.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <nn/gfx/gfx_ResTexture.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include <prim/seadSafeString.h>
#include <utility/aglDynamicTextureAllocator.h>

#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Graphics/aglRenderer.h"
#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "KingSystem/System/UI/euiCapturePane.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMultiFilterMaterial.h"
#include "KingSystem/System/UI/euiNwAllocator.h"
#include "KingSystem/System/UI/ui2dBuildArgSet.h"
#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"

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

void DynamicCapturePane::freeDynamicTexture() {
    if (mMultiFilter && mMultiFilter->mResultTexture)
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
            const sead::LogicalFrameBuffer* frame_buffer =
                renderer->getRenderLayer(0)->mFrameBuffer;
            const sead::BoundBox2f& area = frame_buffer->getPhysicalArea();
            width = area.getSizeX() * width / size.width;
            height = area.getSizeY() * height / size.height;
        }
    }

    mTextureInfo.mTexture = reinterpret_cast<nn::ui2d::ResourceTextureInfo*>(-1);
    mTextureInfo.mWidth = static_cast<u16>(width);
    mTextureInfo.mHeight = static_cast<u16>(height);

    ApplyTextureInfoToMaterial(pane, mTextureInfo, material_index);
}

// NON_MATCHING: the runtime type check is evaluated with a single guard and the width clamp is
// scheduled after it; the texture dimensions and descriptor are identical.
bool SetupTextureInfoByAglTextureData(nn::ui2d::TextureInfo* info, const agl::TextureData& texture,
                                      const agl::TextureCompSel* comp_sel) {
    const auto& accessor = static_cast<const agl::TextureDataAccessor&>(texture);
    u16 width = accessor.mSurface.mWidth;
    if (width < 2)
        width = 1;
    const u16 height = static_cast<u16>(sead::Mathi::max(
        static_cast<s32>(texture.getMinHeight_()), static_cast<s32>(accessor.mSurface.mHeight)));

    if (info != nullptr) {
        info->mWidth = width;
        info->mHeight = height;
    }

    accessor.mTexture.setReference_();
    info->mTexture = reinterpret_cast<nn::ui2d::ResourceTextureInfo*>(
        static_cast<uintptr_t>(accessor.mImageByteSize));
    return true;
}

// NON_MATCHING: the original calls the virtual texture accessor, while the modelled TextureInfo
// reads the texture pointer field directly (the accessor is inlined); the values are identical.
bool SetupAglTextureDataByTextureInfo(agl::TextureData* texture_data,
                                      const nn::ui2d::TextureInfo& info) {
    // The union of a texture resource and a size starts at mWidth in the original.
    nn::gfx::ResTexture* texture = *reinterpret_cast<nn::gfx::ResTexture* const*>(&info.mWidth);
    if (texture == nullptr)
        return false;

    texture->ToData().userDescriptorSlot.value = reinterpret_cast<u64>(info.mTexture);
    agl::g3d::TextureDataInitializerG3D::initialize(texture_data, *texture);
    return true;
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

}  // namespace eui
