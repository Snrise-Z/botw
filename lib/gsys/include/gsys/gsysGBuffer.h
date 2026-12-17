#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <gfx/seadColor.h>
#include <prim/seadSafeString.h>

#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <detail/aglUniformBlock.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
class TextureData;

namespace lght {
class LightPrePass;
}
}  // namespace agl

namespace gsys {

/// The scene's deferred shading G-Buffer: one render target and sampler per G-Buffer buffer, for
/// both the full and the half resolution.
class GBuffer {
public:
    enum class Resolution {
        Full = 0,
        Half = 1,
    };

    enum class BufferType {
        Albedo = 0,
        Normal = 1,
        MaterialId = 2,
        Emission = 3,
        Shadow = 4,
    };

    /// The four masks the material ID expanding shader blends the material ID with.
    enum class MaterialIdMask {
        Red = 0,
        Green = 1,
        Blue = 2,
        Alpha = 3,
    };

    /// The mask of every BufferType bit in ResolutionData::mRenderingFlags.
    static constexpr u32 cAllBufferTypes = (1 << 5) - 1;

    /// The description and the render target of one G-Buffer buffer.
    struct Buffer {
        agl::TextureFormat mFormat;                         // 0x000
        u32 mReduceFilter = 1;                              // 0x004
        sead::Color4f mClearColor = sead::Color4f::cBlack;  // 0x008
        agl::RenderTargetColor mRenderTargetColor;          // 0x018
        s8 mColorTargetIndex = -1;                          // 0x190
        s8 mColorTargetIndexSub = -1;                       // 0x191
        u8 mFlags = 0;                                      // 0x192
    };
    KSYS_CHECK_SIZE_NX150(Buffer, 0x198);

    /// A dynamically allocated texture and the sampler that refers to it.
    struct Texture {
        agl::TextureData* mTextureData = nullptr;  // 0x000
        agl::TextureSampler mSampler;              // 0x008
    };
    KSYS_CHECK_SIZE_NX150(Texture, 0x178);

    /// The buffers and samplers that are used to render one resolution of the G-Buffer.
    struct ResolutionData {
        Texture mTextures[5];             // 0x000
        u32 mRenderingFlags = 0;          // 0x758
        agl::RenderBuffer mRenderBuffer;  // 0x760
        agl::RenderTargetDepth mDepth;    // 0x7c8
    };
    KSYS_CHECK_SIZE_NX150(ResolutionData, 0x940);

    GBuffer();
    virtual ~GBuffer();

    void initialize(sead::Heap* heap);
    void clearRenderingFlags();

    void setMaterialIdMask(MaterialIdMask mask, u8 value);
    bool isRendering() const;

    /// Sets up the render targets and the clear state of the buffers that are rendered to and
    /// returns whether any of them is enabled.
    bool begin(agl::DrawContext* draw_context, const agl::RenderBuffer& render_buffer);
    /// Binds the render buffer of the given resolution and applies its viewport.
    void bindRenderBuffer(agl::DrawContext* draw_context, Resolution resolution) const;
    /// Exchanges the render target slots the albedo and the emission buffer are drawn to.
    void swapRenderTarget();
    /// Sets whether the given buffer is cleared when the G-Buffer is begun, and with which colour.
    void setClearColor(BufferType type, bool clear, const sead::Color4f& color);
    /// Invalidates the GPU write cache of every render target that is currently rendered to.
    void invalidateGPUWriteCache(agl::DrawContext* draw_context,
                                 const sead::SafeStringBase<char>& name,
                                 Resolution resolution) const;

private:
    friend class ModelSceneBuffer;

    /// Set while the material ID buffer still has to be cleared before it is used.
    bool mNeedsClearMaterialId = false;  // 0x008
    /// One bit per pre-shading buffer that has been rendered.
    u8 mPreShadingValidMask = 0;                             // 0x009
    u32 mPreShadingColorMask = 0;                            // 0x00c
    sead::UnsafeArray<ResolutionData, 2> mResolutionData;    // 0x010
    Buffer mBuffers[5];                                      // 0x1290
    agl::UniformBlock mUniformBlock;                         // 0x1a88
    agl::RenderTargetColor _1b00;                            // 0x1b00
    agl::RenderTargetColor _1c78;                            // 0x1c78
    agl::RenderTargetDepth _1df0;                            // 0x1df0
    agl::TextureData* mMaterialIdExpandTexture;              // 0x1f68
    sead::Color4f _1f70;                                     // 0x1f70
    u8 mMaterialIdMask[4];                                   // 0x1f80
    /// The render option of the opaque pass: four channel bits per colour target of the G-Buffer.
    u32 mOpaRenderOption;                                    // 0x1f84
    /// The blend mask of the opaque pass.
    u32 mOpaBlendMask;                                       // 0x1f88
    /// The render option of the translucent pass: four channel bits per colour target.
    u32 mXluRenderOption;                                    // 0x1f8c
    /// The blend mask of the translucent pass.
    u32 mXluBlendMask;                                       // 0x1f90
    u32 _1f94;                                               // 0x1f94
    Buffer mPreShadingBuffers[6];                            // 0x1f98
    Texture mPreShadingTextures[6];                          // 0x2928
    agl::TextureSampler mExpandSampler;                      // 0x31f8
    const agl::lght::LightPrePass* mLightPrePass = nullptr;  // 0x3368
    s8 mLightPrePassIndex = -1;                              // 0x3370
};
KSYS_CHECK_SIZE_NX150(GBuffer, 0x3378);

}  // namespace gsys
