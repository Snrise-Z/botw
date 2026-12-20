#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterObj.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
class TextureData;
}  // namespace agl

namespace agl::sdw {

/// The depth shadow map: the full, reduced and half resolution depth buffers the shadow depths are
/// rendered into, together with the render targets and samplers they are read back through.
class ShadowMap : public utl::IParameterObj, public sead::hostio::Node {
public:
    /// The settings a shadow map is created with. ShadowMap::initialize does not read them; the
    /// depth shadow only copies the cascade count in.
    class CreateArg {
    public:
        s32 mCascadeNum;  // 0x00
    };

    ShadowMap();
    virtual ~ShadowMap();

    /// Sets up the shadow map samplers and the debug texture page.
    void initialize(const CreateArg& arg, sead::Heap* heap);
    /// Allocates the depth buffer the shadow is rendered into.
    void allocDepthBuffer(DrawContext* draw_context, s32 cascade_num, s32 mip_level);

    /// Releases every shadow map buffer.
    void free();
    /// Releases the full resolution shadow map buffers.
    void freeFullOnly();
    /// Releases the half resolution shadow map buffer.
    void freeHalf() const;

    /// Rounds the shadow map resolution up to a multiple of eight.
    void setSize(const sead::Vector2i& size);

    /// Binds and clears the depth buffer, then clears the scissor rectangle of the cascade.
    void beginDepthBuffer(DrawContext* draw_context, s32 cascade_index,
                          const sead::Vector2f& offset, const sead::Vector2f& size);
    /// Expands the hierarchical Z buffer of the cascade and releases the buffers the depth pass no
    /// longer needs once the last cascade is done.
    void endDepthBuffer(DrawContext* draw_context, s32 cascade_index);

    /// Draws the half and quarter resolution copies of the depth buffer the reduce chain reads.
    void drawReduce(DrawContext* draw_context) const;

    /// Draws the variance shadow map: renders the mean and the variance of the depth buffer into
    /// the variance shadow map buffer and blurs it into a temporary buffer and back.
    void drawVariance(DrawContext* draw_context) const;

    /// Draws the shadow map texture the current sampler reads with the depth visualisation.
    void drawDebug(DrawContext* draw_context, s32 cascade_index,
                   const sead::Matrix44f& shadow_matrix, const sead::Matrix34f& view_matrix,
                   const sead::Matrix44f& projection_matrix);

    // The depth shadow configures the parameters directly.
    utl::Parameter<s32> mType;                   // 0x38
    utl::Parameter<s32> mSizeW;                  // 0x58
    utl::Parameter<s32> mSizeH;                  // 0x78
    utl::Parameter<s32> mReduceType;             // 0x98
    utl::Parameter<bool> mEnableHiZ;             // 0xb8
    utl::Parameter<bool> mForceArray;            // 0xd8
    utl::Parameter<bool> mUse16Unorm;            // 0xf8
    utl::Parameter<bool> mAllocWithoutContext;   // 0x118
    utl::Parameter<bool> mAllocFromMem1;         // 0x138
    utl::Parameter<bool> mExpandToMem2;          // 0x158
    utl::Parameter<bool> mExpandAllSlice;        // 0x178
    utl::Parameter<bool> mScissor;               // 0x198
    utl::Parameter<bool> mCreateHalf;            // 0x1b8
    utl::Parameter<s32> mHalfSizeCascadeNum;     // 0x1d8
    utl::Parameter<bool> mCreateQuarter;         // 0x1f8
    utl::Parameter<s32> mQuarterSizeCascadeNum;  // 0x218
    utl::Parameter<bool> mReduceMem1;            // 0x238
    utl::Parameter<f32> mScissorMargin;          // 0x258

    /// The sampler the current pass reads the shadow map through.
    mutable TextureSampler* mpCurrentSampler = nullptr;  // 0x278
    /// The full resolution depth buffer.
    mutable TextureData* mDepthBuffer = nullptr;  // 0x280
    /// The expanded HiZ buffer of the full resolution depth buffer.
    TextureData* mExpandBuffer = nullptr;  // 0x288
    TextureSampler mDepthSampler;          // 0x290
    /// The variance shadow map buffer.
    mutable TextureData* mVsmBuffer = nullptr;  // 0x400
    mutable TextureSampler mVsmSampler;         // 0x408
    /// The depth buffer of the first reduce level, the half resolution shadow map.
    mutable TextureData* mReduceBuffer = nullptr;  // 0x578
    /// The half resolution sampler the scene reads the half shadow map through.
    mutable TextureSampler mHalfSampler;  // 0x580
    /// The depth buffer of the second reduce level, the quarter resolution shadow map.
    mutable TextureData* mHalfBuffer = nullptr;  // 0x6f0
    /// The sampler the reduce chain reads the reduced depth buffer through.
    mutable TextureSampler mReduceSampler;  // 0x6f8
    /// The render target the depth buffer is rendered into.
    RenderTargetDepth mDepthTarget;           // 0x868
    mutable RenderBuffer mRenderBuffer;       // 0x9e0
    mutable RenderTargetColor mColorTarget;   // 0xa48
    mutable RenderTargetDepth mReduceTarget;  // 0xbc0
    mutable TextureSampler mTempSampler;      // 0xd38
    utl::DebugTexturePage mDebugTexturePage;  // 0xea8
    /// Whether the depth buffer was allocated through a draw context.
    mutable bool mDepthBufferWithoutContext = false;  // 0x10e8
    /// Set while the depth buffer has to be reallocated.
    bool mDepthBufferDirty = false;  // 0x10e9
};
KSYS_CHECK_SIZE_NX150(ShadowMap, 0x10f0);

}  // namespace agl::sdw
