#include "gsys/gsysModelRenderContext.h"

#include <new>

#include <common/aglDrawContext.h>
#include <common/aglRenderBuffer.h>
#include <driver/aglGraphicsDriverMgr.h>
#include <gfx/seadFrameBuffer.h>
#include <gfx/seadViewport.h>
#include <mc/seadCoreInfo.h>

#include "gsys/gsysModelRenderCache.h"
#include "gsys/gsysModelRenderQueue.h"
#include "gsys/gsysModelRenderUnitSortNode.h"
#include "gsys/gsysModelUnit.h"
#include "gsys/gsysModelWorkBuffer.h"
#include "gsys/gsysShaderContext.h"

namespace gsys {

namespace {

// Maps each PassTextureType to the default sampler used when no texture has been pushed. The
// first five entries of sDefaultPassTextureSamplers are reserved, hence the offset below.
const s32 cPassTextureSamplerIndex[] = {
    23, 24, 24, 24, 7, 3, 7, 7,  7,  2,  2,  7,  7,  2,  9,  7,  2,  2,  22, 7,  7,  5,
    9,  2,  2,  2,  2, 2, 2, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23,
};

constexpr s32 cPassTextureSamplerIndexBase = 5;

/// Draws the sorted entries of a render queue that match `mask` with `cache`.
///
/// The template parameters select one of the variants of the draw loop: filtering the entries by
/// their Xlu Z pre-pass slot, loading the occlusion query of the render unit and marking the
/// entries as drawn. ModelRenderContext::draw picks the variant through cDrawQueueNodesFuncs.
template <bool tFilterXluZPrePass, bool tLoadOcclusionQuery, bool tMarkDrawn>
void drawQueueNodes(ModelRenderUnitSortNode* const* nodes, s32 num, ModelRenderCache* cache,
                    const u32& mask, u32 xlu_z_pre_pass_index, u32 pass) {
    if (num < 1)
        return;

    for (s32 i = 0; i < num; ++i) {
        ModelRenderUnitSortNode* node = nodes[i];
        if ((node->mFlags & mask) == 0)
            continue;

        if (tFilterXluZPrePass && node->mXluZPrePassIndex != xlu_z_pre_pass_index)
            continue;

        if (((node->mSubMeshIndex >> 2) & 0x3) != cache->mShaderVariation) {
            cache->mShaderVariation = static_cast<s8>((node->mSubMeshIndex >> 2) & 0x3);
            cache->reset();
        }

        if (cache->mRenderStateBit != node->mRenderStateBit)
            cache->setRenderStateBit(node->mRenderStateBit);

        if (tLoadOcclusionQuery &&
            (cache->mRenderFlags & ModelRenderCache::Flag_LoadOcclusionQuery) != 0)
            cache->loadOcclusionQuery(node->mUnit->getModelUnit()->getOcclusionQuery());

        node->mUnit->draw(cache, (node->mSubMeshIndex >> 4) & 0x7, pass);

        if (tMarkDrawn)
            node->mRenderStateBit |= ModelRenderUnitSortNode::RenderStateFlag_Drawn;
    }
}

using DrawQueueNodesFunc = void (*)(ModelRenderUnitSortNode* const*, s32, ModelRenderCache*,
                                    const u32&, u32, u32);

/// The variants of drawQueueNodes, indexed by the Xlu Z pre-pass filter, the occlusion query and
/// the mark-as-drawn bits of DrawArg::mPassFlags.
const DrawQueueNodesFunc cDrawQueueNodesFuncs[8] = {
    &drawQueueNodes<false, false, false>, &drawQueueNodes<true, false, false>,
    &drawQueueNodes<false, false, true>,  &drawQueueNodes<true, false, true>,
    &drawQueueNodes<false, true, false>,  &drawQueueNodes<true, true, false>,
    &drawQueueNodes<false, true, true>,   &drawQueueNodes<true, true, true>,
};

}  // namespace

// The default samplers used when no texture has been pushed for a pass. The game looks this up
// through a global pointer; the first five entries of the table are reserved, hence the offset.
extern const agl::TextureSampler* const* sDefaultPassTextureSamplers;

ModelRenderContext::CreateArg::CreateArg() : mNumContexts(8), mNumViews(1) {}

ModelRenderContext::DrawArg::DrawArg(const sead::SafeStringBase<char>& name,
                                     const ModelRenderQueue& queue, const sead::BitFlag<u32>& mask,
                                     u32 flags, ModelEnum::ShaderAssignType assign_type,
                                     int pass_view_proj_index, u32 pass_flags,
                                     u32 xlu_z_pre_pass_index)
    : mName(name), mQueue(&queue), mMask(mask), mFlags(flags), mShaderAssignType(assign_type),
      mPassViewProjIndex(pass_view_proj_index), mPassFlags(pass_flags),
      mXluZPrePassIndex(xlu_z_pre_pass_index) {}

ModelRenderContext::DrawArg::DrawArg(const sead::SafeStringBase<char>& name,
                                     const ModelRenderQueue& queue, const sead::BitFlag<u32>& mask,
                                     ModelEnum::ShaderAssignType assign_type,
                                     int pass_view_proj_index, u32 pass_flags,
                                     u32 xlu_z_pre_pass_index)
    : mName(name), mQueue(&queue), mMask(mask), mShaderAssignType(assign_type),
      mPassViewProjIndex(pass_view_proj_index), mPassFlags(pass_flags),
      mXluZPrePassIndex(xlu_z_pre_pass_index) {}

ModelRenderContext::CallbackArg::CallbackArg(Timing timing)
    : mTiming(timing), mCache(nullptr), _10(0) {}

// NON_MATCHING: the previous pass texture array is cleared with a memset instead of the original
// per-element loop, and the remaining member initialisation is scheduled differently.
ModelRenderContext::ModelRenderContext()
    : mViewIndex(0), mShaderAssignVariation(0), mFlags(0), _0b(0), mDefaultPassTextureType(0xff),
      mNumViews(0), mViews(nullptr), mShaderContext(nullptr), mRenderBuffer(nullptr),
      mFrameBuffer(nullptr), mViewport(nullptr), mForceBlendColor(1.0f, 1.0f, 1.0f, 1.0f),
      mLineWidth(1.0f), mPointSize(1.0f) {
    for (s32 i = 0; i < cNumPassTextureTypes; ++i)
        mPassTextures[i] =
            sDefaultPassTextureSamplers[cPassTextureSamplerIndex[i] + cPassTextureSamplerIndexBase];

    for (s32 i = 0; i < cNumPassTextureTypes; ++i)
        mPrevPassTextures[i] = nullptr;

    mStatistics = {};
}

ModelRenderContext::~ModelRenderContext() {
    if (ShaderContext* shader_context = mShaderContext) {
        shader_context->~ShaderContext();
        operator delete(shader_context);
    }
    mShaderContext = nullptr;

    if (View* views = mViews) {
        operator delete[](views);
        mViews = nullptr;
        mNumViews = 0;
    }
}

// NON_MATCHING: same memset for the previous pass texture array as the constructor, and the
// identity matrix reset reloads the constant instead of keeping it in registers.
void ModelRenderContext::clear() {
    mFlags = 0;
    mViewport = nullptr;
    mFrameBuffer = nullptr;

    View* view = mViews;
    for (s32 i = mNumViews; i != 0; --i, ++view) {
        view->mViewMatrix = sead::Matrix34f::ident;
        view->mInvViewMatrix = sead::Matrix34f::ident;
    }

    for (s32 i = 0; i < cNumPassTextureTypes; ++i)
        mPassTextures[i] =
            sDefaultPassTextureSamplers[cPassTextureSamplerIndex[i] + cPassTextureSamplerIndexBase];

    for (s32 i = 0; i < cNumPassTextureTypes; ++i)
        mPrevPassTextures[i] = nullptr;

    mStatistics = {};
}

void ModelRenderContext::initialize(const CreateArg& arg, sead::Heap* heap) {
    mShaderContext = new (heap, 8) ShaderContext();
    mShaderContext->initialize(arg.mNumContexts, arg.mNumViews, heap);

    const s32 num_views = arg.mNumViews;
    if (num_views > 0) {
        View* views = new (heap, 0x10, std::nothrow) View[num_views];
        if (views != nullptr) {
            mNumViews = num_views;
            mViews = views;
        }
    }

    for (s32 i = 0; i < cNumPolygonOffsetTypes; ++i)
        mPolygonOffsets[i] = {0.0f, 0.0f};
}

void ModelRenderContext::pushPassTexture(PassTextureType type, const agl::TextureSampler* sampler) {
    const s32 i = static_cast<s32>(type);
    const agl::TextureSampler* prev = mPassTextures[i];
    mPassTextures[i] = sampler;
    mPrevPassTextures[i] = prev;
}

void ModelRenderContext::popPassTexture(PassTextureType type) {
    const s32 i = static_cast<s32>(type);
    if (mPrevPassTextures[i] != nullptr) {
        mPassTextures[i] = mPrevPassTextures[i];
        mPrevPassTextures[i] = nullptr;
    }
}

void ModelRenderContext::setPolygonOffset(ModelEnum::PolygonOffsetType type, f32 units,
                                          f32 factor) {
    PolygonOffset& offset = mPolygonOffsets[static_cast<s32>(type)];
    offset.mUnits = units;
    offset.mFactor = factor;
}

// NON_MATCHING: the frustum plane and bounding box copies use scalar loads and stores instead
// of the original vector-lane moves.
void ModelRenderContext::calcView(int view_index, const sead::Matrix34f& view_matrix,
                                  const sead::Projection& projection,
                                  const sead::Matrix34f& view_matrix2) {
    View* view =
        static_cast<u32>(view_index) < static_cast<u32>(mNumViews) ? &mViews[view_index] : mViews;

    view->mViewMatrix = view_matrix;
    view->mInvViewMatrix.setInverse(view_matrix);
    view->mCulling.update(view_matrix2, projection);

    view->mFrustumFlags = 0;
    view->mPlaneNum = 0;

    for (s32 i = 0; i < 6; ++i) {
        if (i == 2 && (view->mFrustumMode & 1) != 0)
            continue;

        const sead::Vector4f& src = view->mCulling.mPlanes[i];
        Plane& dst = view->mPlanes[view->mPlaneNum];
        dst.mNormal = sead::Vector4f(src.x, src.y, src.z, 0.0f);
        dst.mDistance = src.w;
        ++view->mPlaneNum;
    }

    view->mFrustumMin =
        sead::Vector4f(view->mCulling.mMin.x, view->mCulling.mMin.y, view->mCulling.mMin.z, 0.0f);
    view->mFrustumMax =
        sead::Vector4f(view->mCulling.mMax.x, view->mCulling.mMax.y, view->mCulling.mMax.z, 0.0f);
    view->mFrustumFlags = 0;
}

// NON_MATCHING: the view pointer is based on the culling subobject rather than on the view
// itself; the rest of the register allocation also differs.
void ModelRenderContext::calcGPU(bool enable) const {
    const s32 num_views = mNumViews;
    for (s32 i = 0; i < num_views; ++i) {
        const View* view = mViews + i;
        mShaderContext->calcGpuViewFlush(i, view->mViewMatrix, view->mCulling.mProjectionMatrix,
                                         view->mCulling, false, enable);
    }
}

// NON_MATCHING: only instruction scheduling and stack slot assignment differ: the original keeps
// the mask and callback temporaries in one stack slot while ours gives the temporaries of the two
// occlusion query core numbers their own slots, and the pass flag computations are scheduled a few
// instructions apart. Both versions emit the same instructions otherwise.
void ModelRenderContext::draw(agl::DrawContext* draw_context, const DrawArg& arg) const {
    if (arg.mQueue->mUnitNum < 1)
        return;
    if ((arg.mQueue->mFlags & arg.mMask) == 0)
        return;
    if ((mFlags & Flag_DisableDraw) != 0)
        return;

    u32 cache_flags = ((arg.mPassFlags >> 2) & 0x4) | ((arg.mPassFlags & 0x4) << 1) |
                      ((arg.mPassFlags & 0x8) << 1);
    u32 render_option = arg.mRenderOption;
    // Shader assignment 6 turns on the extra render options.
    if (static_cast<s32>(arg.mShaderAssignType) == 6)
        render_option |= 0xf0;
    if (mShaderAssignVariation == 1)
        cache_flags |= 0x10;
    else if (mShaderAssignVariation == 2)
        cache_flags |= 0x20;

    // The cache adds the draw statistics of the pass to the counters of the context.
    ModelRenderCache cache(draw_context, this, arg.mMask, arg.mFlags, arg.mShaderAssignType,
                           arg.mPassFlags, cache_flags, render_option, arg.mDrawObjIndex,
                           const_cast<ModelRenderStatistics*>(&mStatistics));

    cache.setPassViewProjIndex(arg.mPassViewProjIndex);
    cache.setForceBlendColor(mForceBlendColor);

    void* buffer = ModelWorkBuffer::instance()->getBufferPtr(
        static_cast<s32>(sead::CoreInfo::getCurrentCoreId()));
    const u32 free_size = ModelWorkBuffer::instance()->getFreeSize(
        static_cast<s32>(sead::CoreInfo::getCurrentCoreId()));
    cache.mWorkBufferPtr = buffer;
    cache.mWorkBufferFreeSize = free_size;

    cache.setBlendMask(arg.mBlendMask);
    cache.mLodLevel = static_cast<s8>(arg.mLodLevel);
    cache.mPassIndex = arg.mPassIndex;
    cache.mPriority = static_cast<u8>(arg.mPriority);
    if ((mFlags & Flag_LoadOcclusionQuery) != 0)
        cache.mRenderFlags |= ModelRenderCache::Flag_LoadOcclusionQuery;

    if (mCallback) {
        CallbackArg callback_arg(CallbackArg::Timing::BeforeDraw);
        callback_arg.mPassIndex = arg.mPassIndex;
        callback_arg.mCache = &cache;
        mCallback(callback_arg);
    }

    agl::driver::GraphicsDriverMgr::instance()->setLineWidth(draw_context, mLineWidth);
    agl::driver::GraphicsDriverMgr::instance()->setPointSize(draw_context, mPointSize);

    const u32 variant = ((arg.mPassFlags >> 3) & 0x4) | ((arg.mPassFlags & 1) << 1) |
                        (arg.mXluZPrePassIndex != 0xffff);
    cDrawQueueNodesFuncs[variant](arg.mQueue->mUnits, arg.mQueue->mUnitNum, &cache, arg.mMask,
                                  arg.mXluZPrePassIndex, 1);

    if (mCallback) {
        CallbackArg callback_arg(CallbackArg::Timing::AfterDraw);
        callback_arg.mPassIndex = arg.mPassIndex;
        callback_arg.mCache = &cache;
        mCallback(callback_arg);
    }
}

void ModelRenderContext::bindDefaultFrameBuffer(agl::DrawContext* draw_context, bool) const {
    if (mFrameBuffer != nullptr) {
        mFrameBuffer->bind(draw_context);
        mViewport->apply(draw_context, *mFrameBuffer);
    }
}

}  // namespace gsys
