#include "gsys/gsysModelSceneContext.h"

#include <new>

#include <common/aglDrawContext.h>
#include <heap/seadHeap.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/gsysLayer3D.h"
#include "gsys/gsysModelRenderQueue.h"
#include "gsys/gsysORUtil.h"
#include "gsys/gsysParticleDrawArg.h"
#include "gsys/gsysParticleMgr.h"
#include "gsys/gsysShaderContext.h"

namespace gsys {

// The default samplers used when no texture has been pushed for a pass. The game looks this up
// through a global pointer; the first five entries of the table are reserved.
extern const agl::TextureSampler* const* sDefaultPassTextureSamplers;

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
        arg->mFogNear = 1.0f;
        arg->mFogFar = 10000.0f;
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

    if (mLayer->mField09a == 0)
        return;

    const bool skip = (mLayer->mField0c44 & 0x20) != 0 && mLayer->mField230 != nullptr;
    if (!skip && enable_shader_clear) {
        mShaderContext->clear(mViewIndex, view_index);
        mFlags |= 9;
    }
}

bool ModelSceneContext::isQueueMaskValid(QueueType type, const sead::BitFlag<u32>& mask) const {
    if (mRenderQueues == nullptr)
        return false;

    const ModelRenderQueue& queue = mRenderQueues[static_cast<s32>(type)];
    if (queue.mUnitNum < 1)
        return false;

    u32 maskBits = mask.getDirect();
    return (queue.mFlags & maskBits) != 0;
}

const ModelRenderQueue& ModelSceneContext::getRenderQueue(QueueType type) const {
    return mRenderQueues[static_cast<s32>(type)];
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

}  // namespace gsys
