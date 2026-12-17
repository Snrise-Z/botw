#pragma once

#include <basis/seadTypes.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <environment/aglEnvObjMgr.h>
#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglLightMapMgr.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

#include "gsys/gsysSnapshotTextureList.h"

namespace sead {
class Heap;
}

namespace gsys {

class ModelRenderContext;
class ModelRenderQueue;
class SnapshotTexture;

/// The manager that owns the scene's snapshot textures.
class SnapshotTextureMgr : public sead::hostio::Node {
public:
    /// Combines the colour and depth snapshots into the expanded colour texture.
    class ExpansionColor {
    public:
        virtual ~ExpansionColor();

        void draw(agl::DrawContext* draw_context, agl::TextureData* color,
                  const agl::TextureData* depth);

    private:
        agl::RenderTargetColor mColorTarget;  // 0x008
        agl::RenderBuffer mRenderBuffer;      // 0x180
        agl::TextureSampler mTextureSampler;  // 0x1e8
    };
    KSYS_CHECK_SIZE_NX150(ExpansionColor, 0x358);

    SnapshotTextureMgr();
    ~SnapshotTextureMgr();

    void initialize(s32 num_textures, sead::Heap* heap);
    void update();
    void updateGPU();

    void entry(SnapshotTexture* texture);
    void setRenderQueue(ModelRenderQueue* opaque_queue, ModelRenderQueue* xlu_queue);
    void drawTexture(agl::DrawContext* draw_context, ModelRenderContext* render_context);

private:
    void setUpViewInfo(const SnapshotTexture* texture);

    SnapshotTextureList mTextureList;  // 0x008
    SnapshotTextureList mCaptureList;  // 0x020
    SnapshotTextureList mOwnedList;    // 0x038
    /// Queue for the opaque snapshot models.
    ModelRenderQueue* mOpaqueQueue;  // 0x050
    /// Queue for the translucent snapshot models.
    ModelRenderQueue* mXluQueue;                   // 0x058
    SnapshotTexture* mCurrentTexture = nullptr;    // 0x060
    sead::DirectCamera mCamera;                    // 0x068
    sead::DirectProjection mProjection;            // 0x0d0
    agl::RenderTargetColor mColorTarget;           // 0x1c8
    agl::RenderTargetDepth mDepthTarget;           // 0x340
    agl::RenderBuffer mColorBuffer;                // 0x4b8
    agl::RenderTargetColor mColorExpansionTarget;  // 0x520
    agl::RenderBuffer mExpansionBuffer;            // 0x698
    agl::utl::DebugTexturePage mDebugTexturePage;  // 0x700
    bool mEnabled;                                 // 0x940
    // The repository's agl::env::EnvObjMgr model only covers the part the previous callers needed,
    // so it is smaller than the original object. The unmodelled tail is left unnamed for now.
    agl::env::EnvObjMgr mEnvObjMgr;       // 0x948
    u8 _bb0[0x228];                       // 0xbb0
    agl::lght::LightMapMgr mLightMapMgr;  // 0xdd8
    ExpansionColor mExpansionColor;       // 0x3de0
};
KSYS_CHECK_SIZE_NX150(SnapshotTextureMgr, 0x4138);

}  // namespace gsys
