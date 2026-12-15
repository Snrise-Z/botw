#include "KingSystem/System/UI/euiDrawInfoEx.h"

#include <common/aglDrawContext.h>
#include <common/aglRenderBuffer.h>
#include <gfx/seadCamera.h>
#include <gfx/seadDrawContext.h>
#include <gfx/seadFrameBuffer.h>
#include <gfx/seadGraphicsContext.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <nn/ui2d/ui2d_Types.h>

namespace eui {

DrawInfoEx::~DrawInfoEx() = default;

// The compiler emits calls to memcpy for the projection and camera matrix copies instead of
// inlining them as vector loads and stores; the copied matrices and the resulting draw info are
// identical.
// NON_MATCHING: aggregate matrix copies are lowered to memcpy instead of inline vector copies.
void SetupDrawInfoOrtho(nn::ui2d::DrawInfo* draw_info, const nn::ui2d::Size& size) {
    const f32 half_width = size.width * 0.5f;
    const f32 half_height = size.height * 0.5f;
    sead::OrthoProjection projection(0.0f, 300.0f, half_height, -half_height, -half_width,
                                     half_width);
    sead::OrthoCamera camera(projection);
    camera.updateViewMatrix();
    const nn::util::neon::MatrixColumnMajor4x4fType projection_mtx =
        reinterpret_cast<const nn::util::neon::MatrixColumnMajor4x4fType&>(
            projection.getDeviceProjectionMatrix());
    draw_info->SetProjectionMtx(projection_mtx);
    draw_info->mBaseMtx = reinterpret_cast<const nn::util::MatrixT4x3fType&>(camera.getMatrix());
}

// The same memcpy lowering as SetupDrawInfoOrtho, plus the registers used for the half sizes and
// the tangent differ; the projection, camera and resulting draw info are identical.
// NON_MATCHING: aggregate matrix copies are lowered to memcpy and the FP registers are allocated
// differently.
void SetupDrawInfoPerspective(nn::ui2d::DrawInfo* draw_info, const nn::ui2d::Size& size, f32 fov) {
    const f32 half_width = size.width * 0.5f;
    const f32 half_height = size.height * 0.5f;
    const f32 fov_tan = sead::Mathf::tan(fov * 0.5f);
    sead::PerspectiveProjection projection(1.0f, 10000.0f, fov, half_width / half_height);
    sead::LookAtCamera camera(sead::Vector3f(0.0f, 0.0f, half_height / fov_tan),
                              sead::Vector3f::zero, sead::Vector3f::ey);
    camera.updateViewMatrix();
    const nn::util::neon::MatrixColumnMajor4x4fType projection_mtx =
        reinterpret_cast<const nn::util::neon::MatrixColumnMajor4x4fType&>(
            projection.getDeviceProjectionMatrix());
    draw_info->SetProjectionMtx(projection_mtx);
    draw_info->mBaseMtx = reinterpret_cast<const nn::util::MatrixT4x3fType&>(camera.getMatrix());
}

void DrawInfoEx::freeDynamicTexture() {
    for (auto it = mDynamicCapturePanes.begin(); it != mDynamicCapturePanes.end();) {
        auto next = it;
        ++next;
        it->freeDynamicTexture();
        mDynamicCapturePanes.erase(it);
        it = next;
    }
}

void DrawInfoEx::applyRenderBufferInfo(const RenderBufferInfo* info) {
    info->mFrameBuffer->bind(info->mDrawContext);

    if (info->mScissorViewport) {
        info->mViewport->applyViewport(info->mDrawContext, *info->mFrameBuffer);
        info->mScissorViewport->applyScissor(info->mDrawContext, *info->mFrameBuffer);
    } else {
        info->mViewport->apply(info->mDrawContext, *info->mFrameBuffer);
    }

    info->mGraphicsContext->apply(info->mDrawContext);
}

}  // namespace eui
