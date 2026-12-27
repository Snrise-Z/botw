#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglGPUMemAddr.h"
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

/// Screen-space ambient occlusion with per-view targets and a shared sample pattern.
class SSAO : public agl::utl::IParameterIO, public sead::hostio::Node {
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
    ~SSAO() override;
    void initialize(int view_count, sead::Heap* heap);
    void release(s32 view_index);
    void postRead_() override;

    /// The render targets and samplers one SSAO pass draws into.
    class Context {
    public:
        Context();
        ~Context();

        void allocTexture(agl::DrawContext* draw_context, agl::TextureFormat format, int width,
                          int height, int depth, bool arg);

    private:
        friend class SSAO;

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
        agl::TextureData* mMaskTexture = nullptr;          // 0x6c0
        agl::TextureSampler mMaskSampler;                  // 0x6c8
        agl::TextureData* mOcclusionTexture = nullptr;     // 0x838
        agl::TextureSampler mOcclusionSampler;             // 0x840
        agl::RenderBuffer* mViewBuffer = nullptr;          // 0x9b0
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x9b8);

private:
    static constexpr s32 cMaxSamplePairs = 9;
    static bool sUseFarDepthTexture;

    void initRotateTexture_(bool);
    void initSphereVolume_(s32 resolution, bool);
    void drawReduceDepth_(DrawContext* draw_context, s32 view_index,
                          const TextureData& depth) const;
    void drawAlchemyAO_(DrawContext* draw_context, s32 view_index, s32 width, s32 height, f32 near,
                        f32 far, f32 half_fovy, f32 aspect, bool has_depth_target) const;

    mutable sead::Buffer<Context> mViews;  // 0x1d8
    f32 mCenterWeight;                     // 0x1e8
    /// The positive sample of each antipodal pair: offset, sphere thickness and volume fraction.
    sead::Vector4f mSamplePairs[cMaxSamplePairs];  // 0x1ec
    f32 mSampleThickness[cMaxSamplePairs];         // 0x27c
    utl::DebugTexturePage mDebugTexturePage;       // 0x2a0
    s32 mDepthMipLevel;                            // 0x4e0
    s32 mMaskMipLevel;                             // 0x4e4
    bool mUseDepthMask;                            // 0x4e8
    TextureData mRotateTexture;                    // 0x4f0
    TextureSampler mRotateSampler;                 // 0x618
    GPUMemAddrBase mRotateTextureMemory;           // 0x788

public:
    Parameter mParamObj;  // 0x7a0

private:
    utl::Parameter<bool> mIsEnable;                  // 0x7d8
    utl::Parameter<s32> mSsaoType;                   // 0x7f8
    utl::Parameter<f32> mAoFar;                      // 0x818
    utl::Parameter<f32> mRadius;                     // 0x838
    utl::Parameter<f32> mDistanceAttenuation;        // 0x858
    utl::Parameter<f32> mDensity;                    // 0x878
    utl::Parameter<f32> mVariableDistanceMin;        // 0x898
    utl::Parameter<f32> mDepthOffset;                // 0x8b8
    utl::Parameter<s32> mSamplePairNum;              // 0x8d8
    utl::Parameter<f32> mAlchemyRadius;              // 0x8f8
    utl::Parameter<f32> mAlchemyMaxRadius;           // 0x918
    utl::Parameter<f32> mAlchemyBias;                // 0x938
    utl::Parameter<f32> mAlchemyDetectionIntensity;  // 0x958
    utl::Parameter<f32> mAlchemyDensity;             // 0x978
    utl::Parameter<s32> mAlchemySamplePairNum;       // 0x998
    utl::Parameter<s32> mBlurNum;                    // 0x9b8
    utl::Parameter<s32> mMipBlurNum;                 // 0x9d8
};

KSYS_CHECK_SIZE_NX150(SSAO, 0x9f8);

}  // namespace agl::sdw
