#include "KingSystem/System/UI/euiDynamicCapturePane.h"

#include <gfx/seadFrameBuffer.h>
#include <utility/aglDynamicTextureAllocator.h>

#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Graphics/aglRenderer.h"
#include "KingSystem/System/UI/euiCapturePane.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace eui {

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

}  // namespace eui
