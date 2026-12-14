#include "KingSystem/System/UI/euiDynamicCapturePane.h"

#include <cstring>
#include <gfx/seadFrameBuffer.h>
#include <gfx/seadProjection.h>
#include <math/seadMatrix.h>
#include <nn/ui2d/ui2d_DrawInfo.h>
#include <prim/seadSafeString.h>
#include <utility/aglDynamicTextureAllocator.h>

#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Graphics/aglRenderer.h"
#include "KingSystem/System/UI/euiCapturePane.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiNwAllocator.h"
#include "KingSystem/System/UI/ui2dBuildArgSet.h"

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

// NON_MATCHING: the calls, values and control flow are identical; the compiler copies the device
// projection matrix with a memcpy call instead of expanding it to moves, puts the orthographic
// projection operands in different registers, and restores the calculate-context flag before the
// projection is destroyed.
void DynamicCapturePane::Calculate(nn::ui2d::DrawInfo& draw_info,
                                   nn::ui2d::Pane::CalculateContext& context, bool arg) {
    if (!IsVisible() || mAlpha == 0)
        return;

    const bool influenced_alpha = context.mInfluencedAlpha;
    context.mInfluencedAlpha = false;

    nn::util::neon::MatrixColumnMajor4x4fType saved_projection;
    memcpy(&saved_projection, &draw_info.mProjectionMtx, sizeof(saved_projection));

    const nn::ui2d::Size& size = GetSize();
    sead::OrthoProjection projection(0.0f, 300.0f, size.height * 0.5f, size.height * -0.5f,
                                     size.width * -0.5f, size.width * 0.5f);

    nn::util::neon::MatrixColumnMajor4x4fType projection_mtx;
    projection_mtx = *reinterpret_cast<const nn::util::neon::MatrixColumnMajor4x4fType*>(
        &projection.getDeviceProjectionMatrix());
    draw_info.SetProjectionMtx(projection_mtx);
    nn::ui2d::Pane::Calculate(draw_info, context, arg);

    draw_info.SetProjectionMtx(saved_projection);
    context.mInfluencedAlpha = influenced_alpha;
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

}  // namespace eui
