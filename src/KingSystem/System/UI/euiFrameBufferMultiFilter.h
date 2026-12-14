#pragma once

#include <basis/seadTypes.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>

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

namespace agl {
class TextureData;
}

namespace agl::utl {
class MultiFilter;
}

namespace nn::ui2d {
class Pane;
class TextureInfo;
class TexMap;
}  // namespace nn::ui2d

namespace eui {

class DrawInfoEx;
class LayoutEx;
class PictureEx;
class WindowEx;

/// Layout of the nn::ui2d::Material members that the multi filter reaches into. The NintendoWare
/// header does not expose the material's texture maps, so they are described here.
class MultiFilterMaterial {
public:
    u8 _0[0x14];                // 0x00
    u32 mTexMapCounts;          // 0x14, the low two bits hold the number of texture maps
    nn::ui2d::TexMap* mTexMap;  // 0x18
};
KSYS_CHECK_SIZE_NX150(MultiFilterMaterial, 0x20);

/// Layout of the agl::RenderBuffer members that the multi filter uses. The agl header keeps the
/// render targets private, so they are described here.
class MultiFilterRenderBuffer {
public:
    u8 _0[0x20];                                    // 0x00
    agl::RenderTargetColor* mRenderTargetColor[8];  // 0x20
    agl::RenderTargetDepth* mRenderTargetDepth;     // 0x60
};
KSYS_CHECK_SIZE_NX150(MultiFilterRenderBuffer, 0x68);

/// The payload of a pane's "FrameBufferUse" extra user data: the index of the texture map that
/// the capture is applied to, followed by the extra size of the capture.
struct FrameBufferUseData {
    s32 mMaterialIndex;  // 0x00
    s32 mExtraSizeX;     // 0x04
    s32 mExtraSizeY;     // 0x08
};
KSYS_CHECK_SIZE_NX150(FrameBufferUseData, 0x0c);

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
