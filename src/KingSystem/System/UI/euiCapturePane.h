#pragma once

#include <nn/ui2d/ui2d_Pane.h>
#include <nn/util/util_IntrusiveList.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Color4f;
class Heap;
}  // namespace sead

namespace agl {
class RenderBuffer;
class RenderTargetColor;
class TextureData;
namespace utl {
class MultiFilter;
}  // namespace utl
}  // namespace agl

namespace nn::ui2d {
class DrawInfo;
}

namespace eui {

class LayoutEx;

/// A pane that captures its content into a dynamic texture.
///
/// Only the parts of the class that the decompiled dynamic-capture panes use are modelled so far:
/// the shared capture flags and the helpers that read the pane's capture user data.
class CapturePane : public nn::ui2d::Pane {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

    /// State of a capture pane, stored in the low byte of its capture state.
    enum Flag : u8 {
        /// Set once the pane has been initialized and is capturing.
        Flag_Capturing = 1 << 0,
        /// The capture clear color is fully opaque but no color data was given.
        Flag_ClearColorAlphaMax = 1 << 1,
        /// The capture output uses the R10G10B10A2 format.
        Flag_OutputFormatR10G10B10A2 = 1 << 2,
        /// The capture output alpha is fully opaque.
        Flag_OutputAlphaMax = 1 << 3,
        /// The capture should be scaled to the display's original size.
        Flag_OriginalSize = 1 << 4,
        /// Set once the capture setup is finished.
        Flag_SetupDone = 1 << 6,
    };

    /// Renders the pane into the given render target and returns the captured texture.
    static agl::TextureData*
    drawCapture_(nn::ui2d::Pane* pane, nn::ui2d::DrawInfo& draw_info, sead::BitFlag<u8>* flags,
                 agl::utl::MultiFilter* multi_filter, agl::RenderBuffer* render_buffer,
                 agl::RenderTargetColor* render_target_color, sead::Color4f* clear_color,
                 nn::gfx::CommandBuffer& command_buffer);
    /// Reads the "CaptureBGColor"/"CaptureBGAlpha" user data and returns the clear color to use,
    /// or null when no clear color should be applied.
    static sead::Color4f* setupClearColor_(sead::Heap* heap, nn::ui2d::Pane* pane, LayoutEx* layout,
                                           sead::BitFlag<u8>* flags);
    /// Marks the capture as fully opaque when "CaptureOutputAlpha" is 0xff.
    static void setupCaptureOutputAlpha255_(nn::ui2d::Pane* pane, sead::BitFlag<u8>* flags);
    /// Marks the capture as using the display's original size when "CaptureOriginalSize" is
    /// present.
    static void setupCaptureOriginalSize_(nn::ui2d::Pane* pane, sead::BitFlag<u8>* flags);

    /// The pane's link in the owner's capture-pane list.
    nn::util::IntrusiveListNode m_Link;  // 0xe0
    /// The texture info of the captured texture, which can be applied to another pane's material.
    nn::ui2d::TextureInfo mTextureInfo;  // 0xf0
};

}  // namespace eui
