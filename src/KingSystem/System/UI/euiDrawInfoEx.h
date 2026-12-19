#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/ui2d/ui2d_DrawInfo.h>
#include <nn/util/util_IntrusiveList.h>
#include "KingSystem/System/UI/euiDynamicCapturePane.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class DrawContext;
class FrameBuffer;
class GraphicsContext;
class Viewport;
}  // namespace sead

namespace agl {
class DrawContext;
class RenderBuffer;
}  // namespace agl

namespace nn::ui2d {
struct Size;
}

namespace eui {

/// Per-screen draw information.
class DrawInfoEx : public nn::ui2d::DrawInfo {
public:
    /// The render targets and context to apply before drawing a capture.
    struct RenderBufferInfo {
        agl::RenderBuffer* mFrameBuffer;          // 0x00
        sead::GraphicsContext* mGraphicsContext;  // 0x08
        sead::Viewport* mViewport;                // 0x10
        sead::Viewport* mScissorViewport;         // 0x18
        agl::DrawContext* mDrawContext;           // 0x20
    };

    ~DrawInfoEx() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::DrawInfo)

    /// Frees the dynamic textures captured by this draw info.
    void freeDynamicTexture();
    /// Applies the given render buffer info to the current graphics context.
    static void applyRenderBufferInfo(const RenderBufferInfo* info);

    const RenderBufferInfo* mRenderBufferInfo = nullptr;  // 0xf8
    /// Set while a capture is in progress, so panes skip being captured again.
    bool mIsCapturing = false;  // 0x100
    u8 _101[0x108 - 0x101];     // 0x101
    nn::util::IntrusiveList<DynamicCapturePane, nn::util::IntrusiveListMemberNodeTraits<
                                                    DynamicCapturePane, &DynamicCapturePane::m_Link,
                                                    DynamicCapturePane>>
        mDynamicCapturePanes;  // 0x108
    u8 _118[0x08];             // 0x118
};
KSYS_CHECK_SIZE_NX150(DrawInfoEx, 0x120);

/// Sets up a perspective projection on the given draw info.
void SetupDrawInfoPerspective(nn::ui2d::DrawInfo* draw_info, const nn::ui2d::Size& size, f32 fov);

/// Sets up an orthographic projection on the given draw info.
void SetupDrawInfoOrtho(nn::ui2d::DrawInfo* draw_info, const nn::ui2d::Size& size);

}  // namespace eui
