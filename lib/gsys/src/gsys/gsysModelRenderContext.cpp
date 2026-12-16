#include "gsys/gsysModelRenderContext.h"

#include <new>

#include <common/aglDrawContext.h>
#include <common/aglRenderBuffer.h>
#include <gfx/seadFrameBuffer.h>
#include <gfx/seadViewport.h>
#include <gsys/gsysShaderContext.h>

namespace gsys {

namespace {

// Maps each PassTextureType to the default sampler used when no texture has been pushed. The
// first five entries of sDefaultPassTextureSamplers are reserved, hence the offset below.
const s32 cPassTextureSamplerIndex[] = {
    23, 24, 24, 24, 7, 3, 7, 7,  7,  2,  2,  7,  7,  2,  9,  7,  2,  2,  22, 7,  7,  5,
    9,  2,  2,  2,  2, 2, 2, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23,
};

constexpr s32 cPassTextureSamplerIndexBase = 5;

}  // namespace

// The default samplers used when no texture has been pushed for a pass. The game looks this up
// through a global pointer; the first five entries of the table are reserved, hence the offset.
extern const agl::TextureSampler* const* sDefaultPassTextureSamplers;

ModelRenderContext::CreateArg::CreateArg() : mNumContexts(8), mNumViews(1) {}

ModelRenderContext::DrawArg::DrawArg(const sead::SafeStringBase<char>& name,
                                     const ModelRenderQueue& queue, const sead::BitFlag<u32>& mask,
                                     u32 flags, ModelEnum::ShaderAssignType assign_type,
                                     int pass_view_proj_index, u32 pass_texture_type,
                                     u32 instance_index)
    : mName(name), mQueue(&queue), mMask(mask), mFlags(flags), mShaderAssignType(assign_type),
      mPassViewProjIndex(pass_view_proj_index), mPassTextureType(pass_texture_type),
      mInstanceIndex(instance_index) {}

ModelRenderContext::DrawArg::DrawArg(const sead::SafeStringBase<char>& name,
                                     const ModelRenderQueue& queue, const sead::BitFlag<u32>& mask,
                                     ModelEnum::ShaderAssignType assign_type,
                                     int pass_view_proj_index, u32 pass_texture_type,
                                     u32 instance_index)
    : mName(name), mQueue(&queue), mMask(mask), mShaderAssignType(assign_type),
      mPassViewProjIndex(pass_view_proj_index), mPassTextureType(pass_texture_type),
      mInstanceIndex(instance_index) {}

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

void ModelRenderContext::bindDefaultFrameBuffer(agl::DrawContext* draw_context, bool) const {
    if (mFrameBuffer != nullptr) {
        mFrameBuffer->bind(draw_context);
        mViewport->apply(draw_context, *mFrameBuffer);
    }
}

}  // namespace gsys
