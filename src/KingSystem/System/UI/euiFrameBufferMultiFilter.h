#pragma once

#include <basis/seadTypes.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>

#include "KingSystem/System/UI/euiFrameBufferUseData.h"
#include "KingSystem/System/UI/euiMultiFilterMaterial.h"
#include "KingSystem/System/UI/euiMultiFilterRenderBuffer.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl {
class TextureData;
}

namespace agl::utl {
class MultiFilter;
}

namespace nn::ui2d {
class Pane;
class TextureInfo;
}  // namespace nn::ui2d

namespace eui {

class DrawInfoEx;
class LayoutEx;
class PictureEx;
class WindowEx;

/// Runs an agl multi filter over a texture captured from a UI pane and applies the filtered
/// texture to that pane's material.
class FrameBufferMultiFilter {
public:
    FrameBufferMultiFilter();
    virtual ~FrameBufferMultiFilter();

    /// Reads the pane's "FrameBufferUse" and "FrameBufferAlpha" user data and creates the filter.
    void initialize(sead::Heap* heap, const nn::ui2d::Pane& pane, LayoutEx* layout);

    /// Captures the pane into a texture and runs the filter chain over it.
    agl::TextureData* captureAndFilter(const nn::ui2d::Pane& pane, DrawInfoEx& draw_info);

    /// Applies the capture's texture data to the texture map of a picture's material.
    void applyTextureDataToPictureMaterial(PictureEx* picture, nn::ui2d::TextureInfo* info,
                                           const agl::TextureData* texture,
                                           const DrawInfoEx& draw_info);

    /// Applies the capture's texture data to the texture map of a window's materials.
    void applyTextureDataToWindowMaterial(WindowEx* window, nn::ui2d::TextureInfo* info,
                                          const agl::TextureData* texture,
                                          const DrawInfoEx& draw_info);

    /// Releases the texture that captureAndFilter() produced.
    void freeResultTexture(const agl::TextureData* texture);

private:
    agl::utl::MultiFilter* mMultiFilter;        // 0x08
    agl::RenderBuffer mRenderBuffer;            // 0x10
    agl::RenderTargetColor mRenderTargetColor;  // 0x78
    u16 mCaptureSizeX;                          // 0x1f0
    u16 mCaptureSizeY;                          // 0x1f2
    u16 mAlphaCompSel;                          // 0x1f4
    s8 mMaterialIndex;                          // 0x1f6
};
KSYS_CHECK_SIZE_NX150(FrameBufferMultiFilter, 0x1f8);

}  // namespace eui
