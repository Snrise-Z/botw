#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "common/aglTextureData.h"

namespace agl {
class DrawContext;
}

namespace sead {
class Heap;
}

namespace gsys {

/// Manages the off-screen depth buffers that are used to draw a silhouette outline around models.
class Outline : public sead::hostio::Node {
public:
    enum eMode {
        eMode_Disabled = 0,
        eMode_Silhouette = 1,
    };

    /// One off-screen render target that the model silhouette is rendered into.
    class SilhouetteDepthBuffer {
        friend class Outline;

    public:
        SilhouetteDepthBuffer() { setSize(1280, 720); }

        /// Allocates the texture for this slot and makes the depth buffer the active render target.
        void begin(agl::DrawContext* context);

    private:
        void setSize(s32 width, s32 height) {
            mWidth = width;
            mHeight = height;

            const f32 w = static_cast<f32>(width);
            const f32 h = static_cast<f32>(height);
            mRenderBuffer.setVirtualSize(sead::Vector2f(w, h));
            mRenderBuffer.setPhysicalArea(
                sead::BoundBox2f(sead::Vector2f(w > 0.0f ? 0.0f : w, h > 0.0f ? 0.0f : h),
                                 sead::Vector2f(w > 0.0f ? w : 0.0f, h > 0.0f ? h : 0.0f)));
        }

        agl::TextureData* mTextureData = nullptr;   // 0x00
        agl::RenderTargetDepth mRenderTargetDepth;  // 0x08
        agl::RenderBuffer mRenderBuffer;            // 0x180
        agl::TextureSampler mTextureSampler;        // 0x1e8
        s32 mWidth;                                 // 0x358
        s32 mHeight;                                // 0x35c
    };
    KSYS_CHECK_SIZE_NX150(SilhouetteDepthBuffer, 0x360);

    Outline();
    virtual ~Outline();

    void initialize(s32 count, sead::Heap* heap, eMode mode);
    /// True if the outline is drawn as a silhouette rather than an outline.
    bool isSilhouetteEnabled() const { return mMode == eMode_Silhouette; }
    void setSilhouetteDeptBufferSize(s32 width, s32 height, s32 index);
    void beginSilhouetteDepthBuffer(agl::DrawContext* context, s32 index);
    void invalidateSilhouetteDepthBuffer(agl::DrawContext* context, s32 index);
    void endSilhouetteDepthBuffer(s32 index);
    const agl::TextureSampler* getSilhouetteDepthBufferSampler(s32 index) const;

private:
    sead::PtrArray<SilhouetteDepthBuffer> mDepthBuffers;  // 0x08
    eMode mMode;                                          // 0x18
};

}  // namespace gsys
