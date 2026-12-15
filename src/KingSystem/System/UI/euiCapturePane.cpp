#include "KingSystem/System/UI/euiCapturePane.h"

#include <cstring>
#include <gfx/seadColor.h>
#include <gfx/seadProjection.h>
#include <math/seadMatrix.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include <utility/aglDynamicTextureAllocator.h>

#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiNwAllocator.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/ui2dBuildArgSet.h"

namespace eui {

CapturePane::CapturePane(const nn::ui2d::ResPane* res, const nn::ui2d::BuildArgSet& args)
    : nn::ui2d::Pane(res, args), mCaptureFlags(0), mCaptureRequested(1), mCaptureEnabled(0),
      mNeedsDraw(0), mClearColor(nullptr), mMultiFilter(nullptr), mTextureData(nullptr),
      mRenderBuffer(), mRenderTargetColor() {
    setUpCaptureFromExtUserData(static_cast<LayoutEx*>(args.mLayout));
}

// NON_MATCHING: the same members are stored in the same order and the same calls are made; the
// compiler only schedules the texture info's vtable-pointer store and the moves around it
// differently.
CapturePane::CapturePane(const CapturePane& other, LayoutEx* layout)
    : nn::ui2d::Pane(other), mCaptureFlags(0), mCaptureRequested(1),
      mCaptureEnabled(other.mCaptureEnabled), mNeedsDraw(0), mClearColor(nullptr),
      mMultiFilter(nullptr), mTextureData(nullptr), mRenderBuffer(), mRenderTargetColor() {
    setUpCaptureFromExtUserData(layout);
}

CapturePane::~CapturePane() {
    if (mClearColor) {
        delete mClearColor;
        mClearColor = nullptr;
    }
    if (mTextureData) {
        agl::utl::DynamicTextureAllocator::instance()->free(mTextureData);
        mTextureData = nullptr;
    }
}

void CapturePane::freeTextureData_() {
    if (mTextureData) {
        agl::utl::DynamicTextureAllocator::instance()->free(mTextureData);
        mTextureData = nullptr;
    }
}

void CapturePane::setUpCaptureFromExtUserData(LayoutEx* layout) {
    sead::Heap* heap = GetNwAllocatorHeap();
    SetVisible(true);

    mClearColor = setupClearColor_(heap, this, layout, &mCaptureFlags);

    if (FindExtUserDataByName("CaptureWorkFormat"))
        mCaptureFlags.set(Flag_OutputFormatR10G10B10A2);

    setupCaptureOutputAlpha255_(this, &mCaptureFlags);
    setupCaptureOriginalSize_(this, &mCaptureFlags);

    mMultiFilter = InitializeMultiFilter(heap, *this, layout);
    if (mMultiFilter != nullptr)
        mMultiFilter->setUseTextureAlpha(true);

    mRenderBuffer.setRenderTargetColor(0, &mRenderTargetColor);

    memcpy(&mMtx, &sead::Matrix34<float>::ident, sizeof(mMtx));
    SetUserGlobalMatrix(true);

    if (layout->mScreen != nullptr)
        layout->mScreen->mFlags |= Screen::Flag_CaptureEnabled;
}

sead::Color4f* CapturePane::setupClearColor_(sead::Heap* heap, nn::ui2d::Pane* pane,
                                             LayoutEx* layout, sead::BitFlag<u8>* flags) {
    const nn::ui2d::ResExtUserData* color_data = pane->FindExtUserDataByName("CaptureBGColor");
    const nn::ui2d::ResExtUserData* alpha_data = pane->FindExtUserDataByName("CaptureBGAlpha");

    if (color_data != nullptr && color_data->dataLength == 3) {
        const u8* data = reinterpret_cast<const u8*>(color_data->getData());

        sead::Color4f* color =
            new (heap, 8) sead::Color4f(data[0] / 255.0f, data[4] / 255.0f, data[8] / 255.0f, 0.0f);
        if (alpha_data != nullptr) {
            const s32 alpha = *reinterpret_cast<const s32*>(alpha_data->getData());
            color->a = alpha / 255.0f;
        }

        return color;
    }

    if (alpha_data != nullptr) {
        const u32 alpha = *reinterpret_cast<const u32*>(alpha_data->getData());
        if (alpha == 0xff)
            flags->set(Flag_ClearColorAlphaMax);
    }

    return nullptr;
}

void CapturePane::setupCaptureOutputAlpha255_(nn::ui2d::Pane* pane, sead::BitFlag<u8>* flags) {
    const nn::ui2d::ResExtUserData* data = pane->FindExtUserDataByName("CaptureOutputAlpha");
    if (data == nullptr)
        return;

    if (*reinterpret_cast<const u32*>(data->getData()) == 0xff)
        flags->set(Flag_OutputAlphaMax);
}

void CapturePane::setupCaptureOriginalSize_(nn::ui2d::Pane* pane, sead::BitFlag<u8>* flags) {
    if (pane->FindExtUserDataByName("CaptureOriginalSize") != nullptr)
        flags->set(Flag_OriginalSize);
}

// NON_MATCHING: codegen only. The device projection matrix is copied through a library memcpy call
// instead of being loaded and stored as one block, and the CaptureRequested update is a conditional
// select placed before the projection destructor instead of a branch placed after it; the calls,
// expressions and results are identical.
void CapturePane::Calculate(nn::ui2d::DrawInfo& draw_info,
                            nn::ui2d::Pane::CalculateContext& context, bool arg) {
    if (!mCaptureRequested && !mCaptureEnabled)
        return;
    if (!IsVisible())
        return;
    if (GetAlpha() == 0)
        return;

    mNeedsDraw = 1;

    const bool force = context.mForceCalculate;
    context.mForceCalculate = false;
    context.mCalculated = false;

    const nn::util::neon::MatrixColumnMajor4x4fType saved_projection = draw_info.mProjectionMtx;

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
    context.mForceCalculate = force;

    if (context.mCalculated)
        mCaptureFlags.set(Flag_CaptureRequested);
    else
        mCaptureFlags.reset(Flag_CaptureRequested);
}

}  // namespace eui
