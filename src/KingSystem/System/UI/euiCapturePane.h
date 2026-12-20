#pragma once

#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <gfx/seadColor.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace agl {
class TextureData;
namespace utl {
class MultiFilter;
}  // namespace utl
}  // namespace agl

namespace nn::ui2d {
class DrawInfo;
}  // namespace nn::ui2d

namespace uking::ui {
class StaminaGaugePart;
}  // namespace uking::ui

namespace eui {

class LayoutEx;

/// The pane calculation context as the game uses it. The original game was built with a
/// nn::ui2d::Pane::CalculateContext that carries the mCalculated flag the capture panes read back
/// after Pane::Calculate; the copy the NintendoWare library itself was built with predates that
/// flag, so it is modelled here instead.
struct PaneCalculateContext : nn::ui2d::Pane::CalculateContext {
    bool mCalculated;  // 0x28
};
KSYS_CHECK_SIZE_NX150(PaneCalculateContext, 0x30);

/// A pane that captures its content into a dynamic texture.
class CapturePane : public nn::ui2d::Pane {
public:
    /// State of a capture pane, stored in its capture flags.
    enum Flag : u8 {
        /// Set once the pane has been drawn at least once.
        Flag_Capturing = 1 << 0,
        /// The capture clear color is fully opaque but no color data was given.
        Flag_ClearColorAlphaMax = 1 << 1,
        /// The capture output uses the R10G10B10A2 format.
        Flag_OutputFormatR10G10B10A2 = 1 << 2,
        /// The capture output alpha is fully opaque.
        Flag_OutputAlphaMax = 1 << 3,
        /// The capture should be scaled to the display's original size.
        Flag_OriginalSize = 1 << 4,
        /// The pane was drawn as a capture target during the last calculation.
        Flag_CaptureRequested = 1 << 5,
        /// Set once the capture setup is finished.
        Flag_SetupDone = 1 << 6,
    };

    CapturePane(const nn::ui2d::ResPane* res, const nn::ui2d::BuildArgSet& args);
    CapturePane(const CapturePane& other, LayoutEx* layout);
    ~CapturePane() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

    /// Marks the pane so that it captures its content during the next calculation.
    void RequestCapture() { mCaptureRequested = 1; }

    void Calculate(nn::ui2d::DrawInfo& draw_info, nn::ui2d::Pane::CalculateContext& context,
                   bool arg) override;
    void Draw(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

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

private:
    friend class uking::ui::StaminaGaugePart;

    /// Initializes the pane from its capture user data after the base class has been built.
    void setUpCaptureFromExtUserData(LayoutEx* layout);
    /// Allocates the capture texture described by the pane's "CaptureOn" user data.
    void initializeCaptureTextureData_(sead::Heap* heap, const char* name);
    /// Releases the capture texture.
    void freeTextureData_();

    sead::BitFlag<u8> mCaptureFlags;  // 0xda
    /// Set while the pane has been asked to capture its content.
    u8 mCaptureRequested;  // 0xdb
    /// Set while the pane should calculate its capture.
    u8 mCaptureEnabled;  // 0xdc
    /// Set while the pane still has to be drawn into its capture texture.
    u8 mNeedsDraw;                              // 0xdd
    u8 _de[2];                                  // 0xde
    sead::Color4f* mClearColor;                 // 0xe0
    agl::utl::MultiFilter* mMultiFilter;        // 0xe8
    nn::ui2d::TextureInfo mTextureInfo;         // 0xf0
    agl::TextureData* mTextureData;             // 0x108
    agl::RenderBuffer mRenderBuffer;            // 0x110
    agl::RenderTargetColor mRenderTargetColor;  // 0x178
};
KSYS_CHECK_SIZE_NX150(CapturePane, 0x2f0);

}  // namespace eui
