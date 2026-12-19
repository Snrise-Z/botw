#include "gsys/gsysModelDrawObj.h"

#include <basis/seadNew.h>
#include <math/seadMathCalcCommon.h>

#include <gsys/gsysMemBuffer.h>
#include <gsys/gsysModelSharedResource.h>
#include "KingSystem/Graphics/aglUniformBlock.h"

namespace gsys {

ModelDrawObj::CreateArg::CreateArg() : mNumViews(1), mNumRenderViews(1), mUseDynamicEnv(true) {}

// NON_MATCHING: the compiler merges two adjacent halfword stores and schedules the independent
// stores in a different order; the values written are identical.
ModelDrawObj::ModelDrawObj() {
    mIndex = 0;
    mFlags = 3;
    mViewIndex = 0;
    mNumRenderViews = 0;
    mRenderFlags = 0;
    mShapeIndex = 0xffff;
    mViewInfos = nullptr;

    mOcclusionQuery.mSphere.mCenter = sead::Vector3f::zero;
    mOcclusionQuery.mSphere.mRadius = 0.0f;

    mMatrix = sead::Matrix34f::ident;
    mScale = sead::Vector3f::ones;
    mWorldMatrix = sead::Matrix34f::ident;
    mUserParam = nullptr;
    mDynamicEnvInfo = nullptr;
}

ModelDrawObj::~ModelDrawObj() {
    if (mDynamicEnvInfo)
        mDynamicEnvInfo->~ModelDynamicEnvInfo();

    if (mIndex == 0 && mUniformBlock)
        delete mUniformBlock;
}

// NON_MATCHING: the compiler allocates the stack frame and the scratch slots differently; the
// logic and the values written are identical.
bool ModelDrawObj::initialize(ModelDrawObj* objects, int count, const CreateArg& arg,
                              sead::Heap* heap) {
    MemBuffer buffer;

    size_t element_size = arg.mNumViews * sizeof(ModelViewInfo);
    if (arg.mUseDynamicEnv)
        element_size += sizeof(ModelDynamicEnvInfo);

    if (!buffer.tryAlloc(heap, count * element_size + sizeof(agl::UniformBlock), 8))
        return false;

    agl::UniformBlock* ubo = new (buffer.alloc(sizeof(agl::UniformBlock), 8)) agl::UniformBlock();

    for (s32 i = 0; i < count; ++i) {
        ModelDrawObj& object = objects[i];
        object.mIndex = i;

        if (i == 0) {
            ubo->declare(ModelSharedResource::instance()->mInstanceUBO);
            ubo->create(heap, 1, arg.mNumRenderViews * count);
        }

        object.mNumRenderViews = arg.mNumRenderViews;
        object.mUniformBlock = ubo;

        ModelViewInfo* view_infos = nullptr;
        if (arg.mNumViews >= 1) {
            view_infos =
                static_cast<ModelViewInfo*>(buffer.alloc(arg.mNumViews * sizeof(ModelViewInfo), 8));
            for (u32 v = 0; v < arg.mNumViews; ++v)
                new (&view_infos[v]) ModelViewInfo();
        }
        object.mViewInfos = view_infos;

        if (arg.mUseDynamicEnv) {
            ModelDynamicEnvInfo* env =
                static_cast<ModelDynamicEnvInfo*>(buffer.alloc(sizeof(ModelDynamicEnvInfo), 8));
            new (env) ModelDynamicEnvInfo();
            object.mDynamicEnvInfo = env;
        }

        object.mOcclusionQuery.initialize(heap);
        object.mOcclusionQuery.mValidMask = 0;

        for (u32 view = 0; view < arg.mNumRenderViews; ++view) {
            const u32 slot = i * arg.mNumRenderViews + view;
            u8* dst = ubo->mGpuAddr + slot * ubo->mStride;

            f32 zero = 0.0f;
            ubo->setData_(dst, 1, &zero, 0, 1);
            ubo->setData_(dst, 2, &zero, 0, 1);

            s32 index = i;
            ubo->setData_(dst, 3, &index, 0, 1);

            ubo->setData_(dst, 0, &sead::Matrix34f::ident, 0, 3);
            ubo->setData_(dst, 4, &sead::Vector4f::zero, 0, 1);
            ubo->setData_(dst, 5, &sead::Vector4f::zero, 0, 1);

            f32 one = 1.0f;
            ubo->setData_(dst, 6, &one, 0, 1);

            const agl::GPUMemAddrBase addr(
                ubo->mMemAddr, (ubo->mViewStride * ubo->mViewIndex + slot) * ubo->mStride);
            addr.flushCPUCache(ubo->mSize);
        }

        object.updateMtx(sead::Vector3f::zero, 1.0f, sead::Matrix34f::ident);
    }

    return true;
}

// NON_MATCHING: the compiler uses wider loads and stores for the scratch matrix and allocates the
// temporaries differently; the values written are identical.
void ModelDrawObj::updateMtx(const sead::Vector3f& position, float radius_scale,
                             const sead::Matrix34f& matrix) {
    sead::Matrix34f scaled = mMatrix;
    scaled.scaleBases(mScale.x, mScale.y, mScale.z);

    mOcclusionQuery.mSphere.mCenter.x = scaled.m[0][0] * position.x + scaled.m[0][1] * position.y +
                                        scaled.m[0][2] * position.z + scaled.m[0][3];
    mOcclusionQuery.mSphere.mCenter.y = scaled.m[1][0] * position.x + scaled.m[1][1] * position.y +
                                        scaled.m[1][2] * position.z + scaled.m[1][3];
    mOcclusionQuery.mSphere.mCenter.z = scaled.m[2][0] * position.x + scaled.m[2][1] * position.y +
                                        scaled.m[2][2] * position.z + scaled.m[2][3];
    mOcclusionQuery.mSphere.mRadius =
        sead::Mathf::max3(mScale.x, mScale.y, mScale.z) * radius_scale;

    sead::Matrix34f result;
    result.setMul(scaled, matrix);

    // The uniform data below belongs to the next render view of this frame.
    mViewIndex = (mViewIndex + 1) % mNumRenderViews;

    const u32 slot = mNumRenderViews * mIndex + mViewIndex;
    u8* dst = mUniformBlock->mGpuAddr + slot * mUniformBlock->mStride;
    mUniformBlock->setData_(dst, 0, &result, 0, 3);

    const agl::GPUMemAddrBase addr(mUniformBlock->mMemAddr,
                                   (mUniformBlock->mViewStride * mUniformBlock->mViewIndex + slot) *
                                       mUniformBlock->mStride);
    addr.flushCPUCache(mUniformBlock->mSize);

    mWorldMatrix = result;
    mFlags &= ~2;
}

void ModelDrawObj::freeBuffer(ModelDrawObj* objects, int count) {
    for (s32 i = 1; i < count; ++i)
        objects[i].~ModelDrawObj();
    objects[0].~ModelDrawObj();
}

// NON_MATCHING: the compiler schedules the constant uniform-write argument setup before the value
// store; the instructions and the values written are identical.
void ModelDrawObj::setInstanceValue(float value) {
    for (s32 view = 0; view < mNumRenderViews; ++view) {
        const u32 slot = mNumRenderViews * mIndex + view;
        u8* dst = mUniformBlock->mGpuAddr + slot * mUniformBlock->mStride;
        const f32 v = value;
        mUniformBlock->setData_(dst, 2, &v, 0, 1);
    }
}

// NON_MATCHING: the compiler keeps the alpha value in a register and schedules the uniform-write
// setup differently; the values written are identical.
void ModelDrawObj::setXluAlpha(float alpha) {
    const f32 v = alpha;

    const u32 slot = mNumRenderViews * mIndex + mViewIndex;
    u8* dst = mUniformBlock->mGpuAddr + slot * mUniformBlock->mStride;
    mUniformBlock->setData_(dst, 6, &v, 0, 1);

    const agl::GPUMemAddrBase addr(mUniformBlock->mMemAddr,
                                   (mUniformBlock->mViewStride * mUniformBlock->mViewIndex + slot) *
                                       mUniformBlock->mStride);
    addr.flushCPUCache(mUniformBlock->mSize);

    if (v < 1.0f)
        mFlags |= 8;
    else
        mFlags &= ~8;

    if (mFlags & 8) {
        mRenderFlags |= 1;
        mRenderFlags &= ~4;
    } else {
        mRenderFlags &= ~1;
        mRenderFlags |= 4;
    }
}

void ModelDrawObj::setReferenceLocalLightMapObj(const agl::lght::LocalLightMapObj* obj) {
    if (mDynamicEnvInfo)
        mDynamicEnvInfo->setReferenceLocalLightMapObj(obj, true);
}

const agl::lght::LocalLightMapObj* ModelDrawObj::getReferenceLocalLightMapObj() const {
    if (!mDynamicEnvInfo)
        return nullptr;
    return mDynamicEnvInfo->getReferenceLocalLightMapObj();
}

}  // namespace gsys
