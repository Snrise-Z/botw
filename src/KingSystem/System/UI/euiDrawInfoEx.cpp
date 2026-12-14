#include "KingSystem/System/UI/euiDrawInfoEx.h"

#include <common/aglDrawContext.h>
#include <common/aglRenderBuffer.h>
#include <gfx/seadDrawContext.h>
#include <gfx/seadFrameBuffer.h>
#include <gfx/seadGraphicsContext.h>
#include <gfx/seadViewport.h>

namespace eui {

DrawInfoEx::~DrawInfoEx() = default;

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
