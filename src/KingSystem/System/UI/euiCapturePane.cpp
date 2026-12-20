#include "KingSystem/System/UI/euiCapturePane.h"

#include <common/aglDrawContext.h>
#include <common/aglTextureEnum.h>
#include <cstring>
#include <gfx/seadColor.h>
#include <gfx/seadGraphicsContext.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <nn/ui2d/ui2d_Layout.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include <prim/seadSafeString.h>
#include <utility/aglDynamicTextureAllocator.h>
#include <utility/aglImageFilter2D.h>

#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/System/UI/euiDrawInfoEx.h"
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
    PaneCalculateContext& pane_context = static_cast<PaneCalculateContext&>(context);
    pane_context.mCalculated = false;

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

    if (pane_context.mCalculated)
        mCaptureFlags.set(Flag_CaptureRequested);
    else
        mCaptureFlags.reset(Flag_CaptureRequested);
}

// NON_MATCHING: codegen only. The function performs the same allocation, render-target setup,
// sampler state, capture draw and multi-filter calls with the same values as the original; the
// compiler only schedules the loads differently, associates the pane-transform expression in a
// different order and allocates the floating-point registers differently. The function size is
// within 4% of the original.
agl::TextureData* CapturePane::drawCapture_(nn::ui2d::Pane* pane, nn::ui2d::DrawInfo& draw_info,
                                            sead::BitFlag<u8>* flags,
                                            agl::utl::MultiFilter* multi_filter,
                                            agl::RenderBuffer* render_buffer,
                                            agl::RenderTargetColor* render_target_color,
                                            sead::Color4f* clear_color,
                                            nn::gfx::CommandBuffer& command_buffer) {
    const auto* info = static_cast<const DrawInfoEx&>(draw_info).mRenderBufferInfo;
    const nn::ui2d::Size& layout_size = draw_info.mLayout->GetSize();

    const nn::ui2d::Size& pane_size = pane->GetSize();
    f32 scaled_width = pane_size.width;
    f32 scaled_height = pane_size.height;

    if (flags->isOn(Flag_OriginalSize)) {
        const sead::BoundBox2f& area = info->mFrameBuffer->getPhysicalArea();
        scaled_width = area.getSizeX() * scaled_width / layout_size.width;
        scaled_height = area.getSizeY() * scaled_height / layout_size.height;
    }

    const u32 width = static_cast<u32>(scaled_width);
    const u32 height = static_cast<u32>(scaled_height);

    const agl::TextureFormat format = flags->isOn(Flag_OutputFormatR10G10B10A2) ?
                                          agl::TextureFormat::cTextureFormat_R10_G10_B10_A2_uNorm :
                                          agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm;

    agl::TextureData* texture = agl::utl::DynamicTextureAllocator::instance()->alloc(
        info->mDrawContext, sead::SafeString("CapturePaneWork"), format, width, height, 1, nullptr,
        static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);

    render_target_color->applyTextureData(*texture);

    render_buffer->setPhysicalArea(0.0f, 0.0f, static_cast<f32>(width), static_cast<f32>(height));
    render_buffer->setVirtualSize(
        sead::Vector2f(static_cast<f32>(pane_size.width), static_cast<f32>(pane_size.height)));
    ;
    render_buffer->bind(info->mDrawContext);

    sead::Viewport viewport(*render_buffer);

    if (clear_color != nullptr) {
        render_buffer->fastClear(info->mDrawContext, 0, sead::FrameBuffer::cColor, *clear_color,
                                 0.0f, 0, viewport, true);
    } else {
        viewport.apply(info->mDrawContext, *render_buffer);

        agl::RenderTargetColor* src_target = info->mFrameBuffer->getRenderTargetColor(0);
        src_target->invalidateGPUCache(info->mDrawContext);

        agl::TextureSampler sampler(*src_target);
        sampler.setCompSel(
            agl::TextureCompSel::cTextureCompSel_R, agl::TextureCompSel::cTextureCompSel_G,
            agl::TextureCompSel::cTextureCompSel_B,
            flags->isOn(Flag_ClearColorAlphaMax) ? agl::TextureCompSel::cTextureCompSel_One :
                                                   agl::TextureCompSel::cTextureCompSel_Zero);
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

        const auto* src_view = static_cast<const agl::TextureDataAccessor*>(
            static_cast<const agl::TextureData*>(src_target));
        const f32 src_width =
            static_cast<f32>(sead::Mathu::max(static_cast<u32>(src_view->mSurface.mWidth), 1u));
        const f32 src_height =
            static_cast<f32>(sead::Mathu::max(static_cast<u32>(src_view->getMinHeight_()),
                                              static_cast<u32>(src_view->mSurface.mHeight)));

        const nn::util::MatrixT4x3fType& mtx = pane->GetParent()->GetMtx();
        const nn::util::Float3& position = pane->GetPosition();
        const f32 center_x = mtx.m[0][0] * position.x + mtx.m[0][1] * position.y +
                             mtx.m[0][2] * position.z + mtx.m[0][3];
        const f32 center_y = mtx.m[1][0] * position.x + mtx.m[1][1] * position.y +
                             mtx.m[1][2] * position.z + mtx.m[1][3];

        const sead::Vector2f uv_scale(layout_size.width / src_width,
                                      layout_size.height / src_height);
        const sead::Vector2f quad_pos(
            -((center_x - pane_size.width * 0.5f) + layout_size.width * 0.5f),
            (center_y + pane_size.height * 0.5f) - layout_size.height * 0.5f);

        agl::utl::ImageFilter2D::drawTexture(info->mDrawContext, sampler, viewport, uv_scale,
                                             quad_pos);
    }

    info->mGraphicsContext->apply(info->mDrawContext);
    draw_info.mProgramDirty = true;

    const nn::util::neon::MatrixColumnMajor4x4fType saved_projection = draw_info.mProjectionMtx;

    sead::OrthoProjection projection(0.0f, 300.0f, viewport);
    const nn::util::neon::MatrixColumnMajor4x4fType projection_mtx =
        reinterpret_cast<const nn::util::neon::MatrixColumnMajor4x4fType&>(
            projection.getDeviceProjectionMatrix());
    draw_info.SetProjectionMtx(projection_mtx);

    pane->nn::ui2d::Pane::Draw(draw_info, command_buffer);

    draw_info.SetProjectionMtx(saved_projection);

    render_target_color->invalidateGPUCache(info->mDrawContext);

    if (multi_filter != nullptr && (multi_filter->draw(info->mDrawContext, *texture),
                                    multi_filter->mDrawContext.mResultTexture != nullptr)) {
        agl::utl::DynamicTextureAllocator::instance()->free(texture);
        texture = multi_filter->mDrawContext.mResultTexture;
    } else {
        render_buffer->drawFlipYGL_(info->mDrawContext, true, false);
    }

    return texture;
}

}  // namespace eui
