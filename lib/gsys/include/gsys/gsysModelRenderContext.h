#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>

#include <gsys/gsysModelRenderStatistics.h>
#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class GraphicsContext;
class Heap;
class Projection;
class Viewport;
}  // namespace sead

namespace agl {
class DrawContext;
class RenderBuffer;
class TextureSampler;
}  // namespace agl

namespace gsys {

class ModelRenderCache;
class ModelRenderQueue;
class ModelRenderUnitSortNode;
class ParticleCS;
class ShaderContext;

namespace ModelEnum {
enum class ShaderAssignType;
enum class PolygonOffsetType;
}  // namespace ModelEnum

/// A model rendering context shared by all models drawn for a camera.
class ModelRenderContext {
public:
    /// The parameters needed to create a ModelRenderContext.
    struct CreateArg {
        CreateArg();

        s32 mNumContexts;  // 0x00
        s32 mNumViews;     // 0x04
    };
    KSYS_CHECK_SIZE_NX150(CreateArg, 0x08);

    /// The type of a texture that is passed to a shader for a single pass.
    enum class PassTextureType;

    /// Parameters for a single pass draw.
    struct DrawArg {
        DrawArg(const sead::SafeStringBase<char>& name, const ModelRenderQueue& queue,
                const sead::BitFlag<u32>& mask, u32 flags, ModelEnum::ShaderAssignType assign_type,
                int pass_view_proj_index, u32 pass_flags, u32 xlu_z_pre_pass_index);
        DrawArg(const sead::SafeStringBase<char>& name, const ModelRenderQueue& queue,
                const sead::BitFlag<u32>& mask, ModelEnum::ShaderAssignType assign_type,
                int pass_view_proj_index, u32 pass_flags, u32 xlu_z_pre_pass_index);

        sead::SafeStringBase<char> mName;               // 0x00
        const ModelRenderQueue* mQueue;                 // 0x10
        sead::BitFlag<u32> mMask;                       // 0x18
        u32 mFlags = 0;                                 // 0x1c
        ModelEnum::ShaderAssignType mShaderAssignType;  // 0x20
        int mPassViewProjIndex = 0;                     // 0x24
        /// The option flags of the pass. Bit 0 marks the drawn queue entries as drawn, bit 5
        /// enables the occlusion queries and bits 2-4 are handed to the render cache.
        u32 mPassFlags = 0;  // 0x28
        /// The Xlu Z pre-pass slot to draw, or 0xffff to draw every entry.
        u32 mXluZPrePassIndex = 0xffff;  // 0x2c
        u32 mRenderOption = 0xf;         // 0x30
        u32 mBlendMask = 1;              // 0x34
        u32 mDrawObjIndex = 0;           // 0x38
        s32 mLodLevel = -1;              // 0x3c
        /// The index of the render pass, which is handed to the draw callbacks; -1 if unknown.
        s32 mPassIndex = -1;  // 0x40
        u32 mPriority = 0;    // 0x44
    };
    KSYS_CHECK_SIZE_NX150(DrawArg, 0x48);

    /// The argument passed to the model draw callback.
    struct CallbackArg {
        /// When the callback is invoked during a pass.
        enum class Timing { BeforeDraw = 0, RenderStateChange = 1, AfterDraw = 2 };

        CallbackArg(Timing timing);

        Timing mTiming;            // 0x00
        s32 mPassIndex;            // 0x04
        ModelRenderCache* mCache;  // 0x08
        /// Set only for RenderStateChange, before applying the new graphics state.
        sead::GraphicsContext* mGraphicsContext;  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(CallbackArg, 0x18);

    ModelRenderContext();
    virtual ~ModelRenderContext();

    void clear();
    void initialize(const CreateArg& arg, sead::Heap* heap);

    void pushPassTexture(PassTextureType type, const agl::TextureSampler* sampler);
    void popPassTexture(PassTextureType type);

    void setPolygonOffset(ModelEnum::PolygonOffsetType type, f32 factor, f32 units);

    void calcView(int view_index, const sead::Matrix34f& view_matrix,
                  const sead::Projection& projection, const sead::Matrix34f& view_matrix2);

    void draw(agl::DrawContext* draw_context, const DrawArg& arg) const;

    void calcGPU(bool enable) const;

    void bindDefaultFrameBuffer(agl::DrawContext* draw_context, bool a) const;

protected:
    /// The polygon offset values of a single offset type.
    struct PolygonOffset {
        f32 mUnits;   // 0x00
        f32 mFactor;  // 0x04
    };
    KSYS_CHECK_SIZE_NX150(PolygonOffset, 0x08);

    /// One entry of the plane data prepared for the GPU.
    struct Plane {
        sead::Vector4f mNormal;  // 0x00
        f32 mDistance;           // 0x10
        u8 _14[0x0c];            // 0x14
    };
    KSYS_CHECK_SIZE_NX150(Plane, 0x20);

    /// The per-view rendering state.
    struct View {
        sead::Matrix34f mViewMatrix;             // 0x000
        sead::Matrix34f mInvViewMatrix;          // 0x030
        agl::cull::ViewFrustumCulling mCulling;  // 0x060
        u64 _298;                                // 0x298
        sead::Vector4f mFrustumMin;              // 0x2a0
        sead::Vector4f mFrustumMax;              // 0x2b0
        Plane mPlanes[6];                        // 0x2c0
        s32 mPlaneNum;                           // 0x380
        u32 mFrustumFlags;                       // 0x384
        u64 _388;                                // 0x388
        u8 mFrustumMode = 0;                     // 0x390
        u8 _391[0x0f];                           // 0x391
    };
    KSYS_CHECK_SIZE_NX150(View, 0x3a0);

    static constexpr s32 cNumPassTextureTypes = 43;
    static constexpr s32 cNumPolygonOffsetTypes = 8;

    friend class ModelRenderCache;
    friend class ModelSceneBuffer;
    friend class ModelScene;
    friend class ModelSceneDebug;
    friend class ModelSceneFx;
    friend class ModelSceneGI;
    friend class ModelScenePfx;
    friend class ModelSceneShadow;
    friend class ModelUnitDrawArray;
    friend class ParticleCS;
    friend class VfxDrawProcedural;

    /// The rendering flags of the context.
    enum Flag {
        /// Makes the render caches load the occlusion query of the units they draw.
        Flag_LoadOcclusionQuery = 1 << 0,
        /// Disables drawing altogether.
        Flag_DisableDraw = 1 << 1,
    };

    /// The draw loop of draw(). The template parameters select one of its variants: filtering the
    /// queue entries by their Xlu Z pre-pass slot, loading the occlusion query of the render unit
    /// and marking the entries as drawn.
    template <bool tFilterXluZPrePass, bool tLoadOcclusionQuery, bool tMarkDrawn>
    static void drawQueueNodes_(ModelRenderUnitSortNode* const* nodes, s32 num,
                                ModelRenderCache* cache, const u32& mask, u32 xlu_z_pre_pass_index,
                                u32 pass);

    using DrawQueueNodesFunc = void (*)(ModelRenderUnitSortNode* const*, s32, ModelRenderCache*,
                                        const u32&, u32, u32);
    /// The variants of drawQueueNodes_, indexed by the Xlu Z pre-pass filter of
    /// DrawArg::mXluZPrePassIndex and the occlusion query and mark-as-drawn bits of
    /// DrawArg::mPassFlags.
    static const DrawQueueNodesFunc cDrawQueueNodesFuncs[8];

    u8 mViewIndex;                                                       // 0x08
    u8 mShaderAssignVariation;                                           // 0x09
    u8 mFlags;                                                           // 0x0a: Flag
    u8 mDepthShadowCascadeIndex;                                         // 0x0b
    u8 mDefaultPassTextureType;                                          // 0x0c
    u8 _0d[0x03];                                                        // 0x0d
    s32 mNumViews;                                                       // 0x10
    s32 _14;                                                             // 0x14
    View* mViews;                                                        // 0x18
    const agl::TextureSampler* mPassTextures[cNumPassTextureTypes];      // 0x20
    const agl::TextureSampler* mPrevPassTextures[cNumPassTextureTypes];  // 0x178
    PolygonOffset mPolygonOffsets[cNumPolygonOffsetTypes];               // 0x2d0
    ShaderContext* mShaderContext;                                       // 0x310
    agl::RenderBuffer* mRenderBuffer;                                    // 0x318
    agl::RenderBuffer* mFrameBuffer;                                     // 0x320
    sead::Viewport* mViewport;                                           // 0x328
    ModelRenderStatistics mStatistics;                                   // 0x330
    sead::Color4f mForceBlendColor;                                      // 0x34c
    f32 mLineWidth;                                                      // 0x35c
    f32 mPointSize;                                                      // 0x360
    u8 _364[0x04];                                                       // 0x364
    /// Invoked around every draw; mutable because draw() is const but the callback is not.
    mutable sead::AnyDelegate1<CallbackArg const&> mCallback;  // 0x368
};
KSYS_CHECK_SIZE_NX150(ModelRenderContext, 0x388);

}  // namespace gsys
