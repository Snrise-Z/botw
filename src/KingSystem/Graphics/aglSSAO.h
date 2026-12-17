#pragma once

#include <basis/seadTypes.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "common/aglTextureData.h"
#include "common/aglTextureEnum.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
}

namespace agl::sdw {

/// A screen space ambient occlusion buffer.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the members and interface the decompiled callers need.
class SSAO : public agl::utl::IParameterIO {
public:
    /// The SSAO parameter object. It forwards the post-read callback to the parameter IO that
    /// owns it.
    class Parameter : public agl::utl::IParameterObj {
    public:
        explicit Parameter(SSAO& ssao) : mSSAO(&ssao) {}

    protected:
        void postRead_() override;

    private:
        SSAO* mSSAO;  // 0x30
    };

    SSAO();
    void initialize(int cascade_num, sead::Heap* heap);

    /// The render targets and samplers one SSAO pass draws into.
    class Context {
    public:
        Context();
        ~Context();

        void allocTexture(agl::DrawContext* draw_context, agl::TextureFormat format, int width,
                          int height, int depth, bool arg);

    private:
        const agl::TextureData* mAoTexture = nullptr;      // 0x000
        const agl::TextureData* mSsaoTexture = nullptr;    // 0x008
        agl::RenderBuffer mRenderBuffer;                   // 0x010
        agl::RenderTargetColor mRenderTarget;              // 0x078
        agl::TextureData* mDepthTexture = nullptr;         // 0x1f0
        agl::TextureSampler mDepthSampler;                 // 0x1f8
        agl::TextureData* mReducedDepthTexture = nullptr;  // 0x368
        agl::RenderBuffer mReducedDepthBuffer;             // 0x370
        agl::RenderTargetColor mReducedDepthTarget;        // 0x3d8
        agl::TextureSampler mReducedDepthSampler;          // 0x550
        agl::TextureData* mBlurTexture = nullptr;          // 0x6c0
        agl::TextureSampler mBlurSampler;                  // 0x6c8
        agl::TextureData* mOcclusionTexture = nullptr;     // 0x838
        agl::TextureSampler mOcclusionSampler;             // 0x840
        agl::RenderBuffer* mViewBuffer = nullptr;          // 0x9b0
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x9b8);

private:
    u8 _1d0[0x7a0 - 0x1d0];

public:
    agl::utl::IParameterObj mParamObj;  // 0x7a0

private:
    u8 _7d0[0x9f8 - 0x7d0];
};

KSYS_CHECK_SIZE_NX150(SSAO, 0x9f8);

}  // namespace agl::sdw
