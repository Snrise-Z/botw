#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <gfx/seadViewport.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysModelRenderQueue.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
}

namespace gsys {

class Layer3D;
class ModelRenderCache;
class ModelRenderQueue;
class ParticleDrawArg;
class ParticleMgr;
class RenderBufferContext;
class ShaderContext;

/// The pass of a model that is queued for rendering.
enum class ParticlePass : s32 {
    Opa = 0,
    Xlu = 1,
    Water = 4,
    OpaDepth = 8,
    OpaMask = 0x10,
    /// The pass that is drawn into the reduced quarter-resolution buffer.
    ReducedQuarter = 0x17,
    GBuffer = 0x18,
    GBufferBlend = 0x19,
    GBufferXlu = 0x1a,
    GBufferXluBlend = 0x1b,
};

/// Selects the shader variation used to draw a particle pass.
enum class ParticleShaderType : s32 {
    Normal = 0,
    /// The shader variation that draws only the alpha-tested particles.
    AlphaTestOnly = 1,
    AlphaTest = 2,
};

/// Selects the pass when only alpha-tested particles are drawn.
enum class PtclAOnlyPassType : s32 {
    Opa = 0,
    Xlu = 1,
};

/// Per-view rendering context of a ModelScene. It extends the shared model render context with the
/// scene-specific render queues and particle rendering state.
class ModelSceneContext : public ModelRenderContext, public sead::hostio::Node {
public:
    /// The render queue a model pass is queued in.
    enum class QueueType : s32 {
        Opa = 0,
        Xlu = 1,
        XluZPrePass = 2,
        OpaZPrePass = 3,
        OpaBlend = 4,
    };

    /// The view/projection matrix a pass is drawn with.
    enum class ViewProjType : s32 {
        View = 0,
        ViewProj = 1,
    };

    /// Bits of mFlags.
    enum Flag : u8 {
        /// The context draws the scene.
        Flag_DrawEnabled = 1 << 0,
        /// The context draws its view.
        Flag_CalcView = 1 << 1,
        /// The context draws the background of the scene: the cube map, the snapshot and the
        /// local light map objects.
        Flag_DrawBackground = 1 << 2,
        /// The textures the context rendered have to be released.
        Flag_ReleaseTextures = 1 << 3,
    };

    /// Bits of mRenderFlags: the pass textures the drawn models of the view need.
    enum RenderFlag : u32 {
        /// The models sample the subsurface scattering texture.
        RenderFlag_SSSSS = 1 << 16,
    };

    ModelSceneContext();
    ~ModelSceneContext() override;

    void initializeScene(s32 view_index, s32 num_contexts, sead::Heap* heap, sead::Heap* heap2);
    void calc(bool enable_shader_clear, bool param, s32 view_index);
    /// True if the context draws the scene; the scene only queues jobs for the views that draw.
    bool isDrawEnabled() const { return (mFlags & Flag_DrawEnabled) != 0; }
    bool isQueueMaskValid(QueueType type, const sead::BitFlag<u32>& mask) const;
    const ModelRenderQueue& getRenderQueue(QueueType type) const;
    void drawQueue(agl::DrawContext* draw_context, const sead::SafeStringBase<char>& name,
                   QueueType type, const sead::BitFlag<u32>& mask, u32 a,
                   ModelEnum::ShaderAssignType assign_type, ViewProjType view_proj_type, u32 b,
                   u32 c) const;
    bool isDrawParticle(ParticlePass pass) const;
    void drawParticle(agl::DrawContext* draw_context, const RenderBufferContext& context,
                      ParticlePass pass, ParticleShaderType shader_type, u32 color_mask,
                      ModelRenderCache* cache) const;
    void drawParticle_AlphaTestOnly(agl::DrawContext* draw_context, f32 near, f32 far,
                                    ParticlePass pass, PtclAOnlyPassType a_only_pass,
                                    const sead::Matrix34f& view_matrix,
                                    const sead::Matrix44f& projection_matrix,
                                    const agl::cull::ViewFrustumCulling* culling, int param);

protected:
    friend class ModelSceneBuffer;
    friend class ModelScene;
    friend class ModelSceneFx;
    friend class ModelSceneGI;
    friend class ModelSceneShadow;
    friend class ParticleMgr;

    /// Rendering flags; see Flag.
    u8 mFlags;  // 0x390
    /// Particle flags; bits 0 and 1 enable particle drawing, bit 2 forces it.
    u8 mParticleFlags;  // 0x391
    /// The render view index; -1 means there is no valid view.
    s8 mRenderViewIndex;    // 0x392
    u8 mParticlePassIndex;  // 0x393
    /// The layer this context is rendered into, if any.
    Layer3D* mLayer;  // 0x398
    /// The particle draw argument of this context.
    ParticleDrawArg* mParticleDrawArg;  // 0x3a0
    u64 mField3a8;                      // 0x3a8 (zero-initialized, not otherwise used yet)
    /// The render queues of this context, indexed by QueueType.
    sead::UnsafeArray<ModelRenderQueue, 5>* mRenderQueues;  // 0x3b0
    f32 mField3b8;                                          // 0x3b8
    f32 mField3bc;                                          // 0x3bc
    f32 mField3c0;                                          // 0x3c0
    f32 mField3c4;                                          // 0x3c4
    /// The pass texture bits the drawn models of the view need; see RenderFlag.
    u32 mRenderFlags;        // 0x3c8
    u8 _3cc[0x3d0 - 0x3cc];  // 0x3cc
    /// The viewport of this context; ModelRenderContext::mViewport points at it.
    sead::Viewport mViewport;  // 0x3d0
};
KSYS_CHECK_SIZE_NX150(ModelSceneContext, 0x3f8);

}  // namespace gsys
