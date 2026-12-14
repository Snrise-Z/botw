#include "KingSystem/System/UI/euiFrameBufferMultiFilter.h"

#include <nn/ui2d/ui2d_Window.h>

#include "KingSystem/System/UI/euiDynamicCapturePane.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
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

    reinterpret_cast<MultiFilterRenderBuffer*>(&mRenderBuffer)->mRenderTargetColor[0] =
        &mRenderTargetColor;

    const nn::ui2d::ResExtUserData* alpha_data = pane.FindExtUserDataByName("FrameBufferAlpha");
    if (alpha_data) {
        const s32 alpha = *reinterpret_cast<const s32*>(alpha_data->getData());
        if (alpha == 0xff)
            mAlphaCompSel = 1;
        else if (alpha == 0)
            mAlphaCompSel = 0;
    }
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

}  // namespace eui
