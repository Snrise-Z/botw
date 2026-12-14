#include "KingSystem/System/UI/euiFrameBufferMultiFilter.h"

#include <common/aglRenderBuffer.h>
#include <common/aglTextureData.h>
#include <math/seadMathCalcCommon.h>
#include <nn/ui2d/ui2d_LayoutSizeView.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include <nn/ui2d/ui2d_Window.h>
#include <utility/aglDynamicTextureAllocator.h>
#include <utility/aglMultiFilter.h>

#include "KingSystem/Graphics/aglTextureDataAccessor.h"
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

// NON_MATCHING: the library models agl::TextureData::getMinHeight_ as returning a 16-bit value,
// so the compiler widens it before taking the maximum and compares it unsigned; the original
// compares the wider value directly and compares it signed. The values, calls and logic are the
// same; the instruction schedule around the texture coordinate matrix stores also differs
// slightly.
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
    if (mMultiFilter != nullptr && mMultiFilter->mResultTexture != nullptr) {
        mMultiFilter->freeResultTexture();
    } else {
        agl::utl::DynamicTextureAllocator::instance()->free(texture);
    }
}

}  // namespace eui
