#include "gsys/gsysModelSceneContext.h"

#include <new>

#include <common/aglDrawContext.h>
#include <gfx/seadGraphicsContext.h>
#include <heap/seadHeap.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/gsysLayer3D.h"
#include "gsys/gsysModelRenderCache.h"
#include "gsys/gsysModelRenderQueue.h"
#include "gsys/gsysORUtil.h"
#include "gsys/gsysParticleDrawArg.h"
#include "gsys/gsysParticleMgr.h"
#include "gsys/gsysRenderBufferContext.h"
#include "gsys/gsysShaderContext.h"

namespace gsys {

// The default samplers used when no texture has been pushed for a pass. The game looks this up
// through a global pointer; the first five entries of the table are reserved.
extern const agl::TextureSampler* const* sDefaultPassTextureSamplers;

namespace {

/// Computes the position of the camera in world space from a view matrix.
sead::Vector3f calcCameraPosition(const sead::Matrix34f& m) {
    return sead::Vector3f(-(m.m[0][0] * m.m[0][3]) - m.m[1][0] * m.m[1][3] - m.m[2][0] * m.m[2][3],
                          -(m.m[0][1] * m.m[0][3]) - m.m[1][1] * m.m[1][3] - m.m[2][1] * m.m[2][3],
                          -(m.m[0][2] * m.m[0][3]) - m.m[1][2] * m.m[1][3] - m.m[2][2] * m.m[2][3]);
}

}  // namespace

ModelSceneContext::ModelSceneContext()
    : mFlags(0x30), mParticleFlags(0x01), mParticlePassIndex(0), mLayer(nullptr),
      mParticleDrawArg(nullptr), mField3a8(0), mField3b8(1000.0f), mField3bc(-1000.0f),
      mField3c0(-1000.0f), mField3c4(0.2f), mRenderFlags(0) {}

ModelSceneContext::~ModelSceneContext() {
    if (mLayer != nullptr)
        mLayer->setModelScene(nullptr);

    if (mParticleDrawArg != nullptr) {
        delete mParticleDrawArg;
        mParticleDrawArg = nullptr;
    }
}

// NON_MATCHING: the three sampler assignments are scheduled differently and the viewport copy is
// grouped as two words instead of a doubleword plus a word because the sead::Viewport stub lays
// its depth range out differently.
void ModelSceneContext::initializeScene(s32 view_index, s32 num_contexts, sead::Heap* heap,
                                        sead::Heap* heap2) {
    ParticleDrawArg* arg = new (heap, 8) ParticleDrawArg(view_index);
    mParticleDrawArg = arg;

    if (ParticleMgr* mgr = ParticleMgr::instance()) {
        // Views that exist get the water and metaball light maps; the others fall back to the
        // default particle texture.
        arg->mParticleTexture0 = sDefaultPassTextureSamplers[12];
        arg->mParticleTexture1 = sDefaultPassTextureSamplers[27];
        arg->mParticleTexture2 = sDefaultPassTextureSamplers[12];
        arg->mNear = 1.0f;
        arg->mFar = 10000.0f;
        arg->applySystem(mgr->mPtclSystem);
    }

    mViewIndex = static_cast<u8>(view_index);

    ModelRenderContext::CreateArg create_arg;
    create_arg.mNumContexts = num_contexts;
    // The maximum number of views a scene context can be rendered for.
    create_arg.mNumViews = 26;
    ModelRenderContext::initialize(create_arg, heap);

    mFlags = (mFlags & 0xf8) | 2;

    if (mLayer != nullptr) {
        ModelRenderContext::clear();
        mRenderViewIndex = -1;
        mRenderQueues = nullptr;
        mViewport = mLayer->mRenderViewport;
        ModelRenderContext::mViewport = &mViewport;
    }

    mDefaultPassTextureType = 0;

    for (u32 i = 3; i < 21; ++i) {
        // Views past the third use a secondary frustum; non-existent views collapse onto view 0.
        ModelRenderContext::View* view = i < static_cast<u32>(mNumViews) ? &mViews[i] : mViews;
        view->mFrustumMode = 1;
    }

    if (heap2 != nullptr) {
        sead::FormatFixedSafeString<1024> name("視点:%d", view_index);
        ORUtil::setNodeMetaIcon(this, ORUtil::Icon::Config, heap2);
    }
}

// NON_MATCHING: the guard condition is emitted as two branches instead of a materialised boolean,
// and the viewport copy is grouped like in initializeScene.
void ModelSceneContext::calc(bool enable_shader_clear, [[maybe_unused]] bool param,
                             s32 view_index) {
    mFlags = (mFlags & 0xf8) | 2;

    if (mLayer == nullptr)
        return;

    ModelRenderContext::clear();
    mRenderViewIndex = -1;
    mRenderQueues = nullptr;
    mViewport = mLayer->mRenderViewport;
    ModelRenderContext::mViewport = &mViewport;

    if (mLayer->mDisplayMask == 0)
        return;

    const bool skip = (mLayer->mRenderFlags & 0x20) != 0 && mLayer->mOverlayTexture != nullptr;
    if (!skip && enable_shader_clear) {
        mShaderContext->clear(mViewIndex, view_index);
        mFlags |= 9;
    }
}

const ModelRenderQueue& ModelSceneContext::getRenderQueue(QueueType type) const {
    return (*mRenderQueues)[static_cast<s32>(type)];
}

bool ModelSceneContext::isQueueMaskValid(QueueType type, const sead::BitFlag<u32>& mask) const {
    if (mRenderQueues == nullptr)
        return false;

    const ModelRenderQueue& queue = (*mRenderQueues)[static_cast<s32>(type)];
    if (queue.mUnitNum < 1)
        return false;

    u32 maskBits = mask.getDirect();
    return (queue.mFlags & maskBits) != 0;
}

void ModelSceneContext::drawQueue(agl::DrawContext* draw_context,
                                  const sead::SafeStringBase<char>& name, QueueType type,
                                  const sead::BitFlag<u32>& mask, u32 a,
                                  ModelEnum::ShaderAssignType assign_type,
                                  ViewProjType view_proj_type, u32 b, u32 c) const {
    ModelRenderContext::DrawArg arg(name, getRenderQueue(type), mask, a, assign_type,
                                    static_cast<int>(view_proj_type), b, c);
    ModelRenderContext::draw(draw_context, arg);
}

bool ModelSceneContext::isDrawParticle(ParticlePass pass) const {
    if ((~mParticleFlags & 3) != 0)
        return false;

    ParticleMgr* mgr = ParticleMgr::instance();
    if (mgr == nullptr)
        return false;

    const ParticleDrawArg* arg = mParticleDrawArg;
    return mgr->isNeedDraw(arg->mParticleGroupList, arg->mParticleGroupCount,
                           1 << static_cast<s32>(pass));
}

// NON_MATCHING: only instruction selection, scheduling and register allocation differ: the
// bounds-checked screen buffer lookup is computed once before the particle flag test instead of in
// both of its branches, the texture buffer index is widened before the multiply instead of after
// it, the shader type condition is materialised with a conditional compare instead of a bit test,
// the near/far distances and the pass texture are reloaded from the render context instead of
// being read once up front, and the frustum parameters are written through reloaded draw argument
// pointers.
void ModelSceneContext::drawParticle(agl::DrawContext* draw_context,
                                     const RenderBufferContext& context, ParticlePass pass,
                                     ParticleShaderType shader_type, u32 color_mask,
                                     ModelRenderCache* cache) const {
    if (!isDrawParticle(pass))
        return;

    ParticleDrawArg* arg = mParticleDrawArg;

    // The textures of the screen buffer that the particle flags select are used when the per-pass
    // textures are enabled; otherwise the first screen buffer is used.
    if (ParticleMgr::instance()->mFlags.isOn(ParticleMgr::Flag::PerPassTextures)) {
        const u32 index = ((mParticleFlags >> 3) & 1) | (pass == ParticlePass::OpaDepth);
        const RenderBufferContext::Context& ctx = context.getContext(mViewIndex);
        arg->mParticleTexture0 = &ctx.mBufferData[1].mSampler0;
        arg->mParticleTexture1 = &ctx.mBufferData[index].mSampler2;
    } else {
        const RenderBufferContext::Context& ctx = context.getContext(mViewIndex);
        arg->mParticleTexture0 = &ctx.mBufferData[1].mSampler0;
        arg->mParticleTexture1 = &ctx.mBufferData[0].mSampler1;
    }
    arg->mParticleTexture2 = mPassTextures[9];

    arg->mNear = mViews->mCulling.mNearDistance;
    arg->mFar = mViews->mCulling.mFarDistance;

    arg->applySystem(ParticleMgr::instance()->mPtclSystem);

    // The alpha-tested particle shader is replaced by the normal one when the particle system asks
    // for it.
    const bool is_alpha_test = shader_type == ParticleShaderType::AlphaTest;
    const bool downgrade_shader =
        ParticleMgr::instance()->mFlags.isOn(ParticleMgr::Flag::NoAlphaTestShader);
    arg->mPass = pass;
    arg->mShaderType = is_alpha_test && downgrade_shader ? ParticleShaderType::Normal : shader_type;
    arg->mAlphaTestPass = PtclAOnlyPassType::Opa;

    // Only the passes that write the depth buffer or the mask are drawn with the default shader
    // mode.
    switch (pass) {
    case ParticlePass::OpaDepth:
    case ParticlePass::OpaMask:
    case ParticlePass::ReducedQuarter:
        arg->mShaderMode = agl::cShaderMode_Invalid;
        break;
    default:
        arg->mShaderMode = agl::cShaderMode_UniformRegister;
        break;
    }

    if (pass == ParticlePass::OpaDepth || pass == ParticlePass::OpaMask) {
        sead::GraphicsContext gc;
        gc.setColorMask(0xffffffff);
        gc.apply(draw_context);

        const View& view = mViews[cache != nullptr ? cache->getPassViewProjIndex() : 0];
        arg->mViewMatrix = view.mViewMatrix;
        arg->mProjectionMatrix = view.mCulling.mProjectionMatrix;
        arg->mCameraPosition = calcCameraPosition(view.mViewMatrix);
        arg->mFrustumCulling = &view.mCulling;
    } else {
        sead::GraphicsContext gc;
        gc.setColorMask(shader_type == ParticleShaderType::AlphaTest ? color_mask : 0xf);
        gc.apply(draw_context);

        const View& view = mViews[cache != nullptr ? cache->getPassViewProjIndex() : 0];
        arg->mViewMatrix = view.mViewMatrix;
        arg->mProjectionMatrix = view.mCulling.mProjectionMatrix;
        arg->mCameraPosition = calcCameraPosition(view.mViewMatrix);
        arg->mFrustumCulling = &view.mCulling;

        mParticleDrawArg->mFrustumAspect = view.mCulling.mAspect;
        mParticleDrawArg->mFrustumFovy = view.mCulling.mFovy;
        mParticleDrawArg->mFrustumTanHalfFovy = view.mCulling.mTanHalfFovy;
        mParticleDrawArg->mFrustumOffsetX = view.mCulling.mOffset.x;
        mParticleDrawArg->mFrustumOffsetY = view.mCulling.mOffset.y;
    }

    arg->mDrawContext = draw_context;

    ParticleMgr::instance()->drawList(draw_context, arg->mParticleGroupList,
                                      arg->mParticleGroupCount, 1u << static_cast<s32>(pass), arg,
                                      (mParticleFlags >> 2) & 1);

    if (shader_type != ParticleShaderType::Normal)
        return;

    if (pass == ParticlePass::GBuffer || pass == ParticlePass::GBufferBlend ||
        pass == ParticlePass::GBufferXlu)
        return;

    ModelRenderContext::bindDefaultFrameBuffer(draw_context, false);
}

// NON_MATCHING: the same calls are made in the same order and the same values are stored; only
// register allocation and instruction scheduling differ: the table of default pass textures is
// read twice for the two particle textures that share an entry instead of once, because the writes
// through the draw argument are not known to leave that table alone, and the draw argument pointer
// is kept live in a register instead of being reloaded from the context.
void ModelSceneContext::drawParticle_AlphaTestOnly(agl::DrawContext* draw_context, f32 near,
                                                   f32 far, ParticlePass pass,
                                                   PtclAOnlyPassType a_only_pass,
                                                   const sead::Matrix34f& view_matrix,
                                                   const sead::Matrix44f& projection_matrix,
                                                   const agl::cull::ViewFrustumCulling* culling,
                                                   [[maybe_unused]] int param) {
    if (!isDrawParticle(pass))
        return;

    ParticleDrawArg* arg = mParticleDrawArg;

    if (ParticleMgr* mgr = ParticleMgr::instance()) {
        arg->mParticleTexture0 = sDefaultPassTextureSamplers[12];
        arg->mParticleTexture1 = sDefaultPassTextureSamplers[27];
        arg->mParticleTexture2 = sDefaultPassTextureSamplers[12];
        arg->mNear = near;
        arg->mFar = far;
        arg->applySystem(mgr->mPtclSystem);
    }

    if (!ParticleMgr::instance()->isNeedDraw(arg->mParticleGroupList, arg->mParticleGroupCount,
                                             1u << static_cast<s32>(pass)))
        return;

    // The alpha-tested particles write neither colour nor a blend of their own; they only pass
    // where the depth and the alpha test of the pass let them through.
    sead::GraphicsContext gc;
    gc.setDepthTestEnable(true);
    gc.setDepthWriteEnable(true);
    gc.setAlphaTestEnable(true);
    gc.setBlendEnableMask(0);
    gc.setColorMask(0);
    gc.apply(draw_context);

    arg->mPass = pass;
    arg->mShaderType = ParticleShaderType::AlphaTestOnly;
    arg->mAlphaTestPass = a_only_pass;

    arg->mViewMatrix = view_matrix;
    arg->mProjectionMatrix = projection_matrix;
    arg->mCameraPosition = calcCameraPosition(view_matrix);
    arg->mFrustumCulling = culling;

    arg->mDrawContext = draw_context;

    ParticleMgr::instance()->drawList(draw_context, arg->mParticleGroupList,
                                      arg->mParticleGroupCount, 1u << static_cast<s32>(pass), arg,
                                      (mParticleFlags >> 2) & 1);
}

}  // namespace gsys
