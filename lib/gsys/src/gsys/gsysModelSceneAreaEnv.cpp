#include <gsys/gsysModelSceneAreaEnv.h>

#include <math/seadMathCalcCommon.h>
#include <mc/seadCoreInfo.h>
#include <nn/g3d/g3d_ResModelData.h>
#include <nn/g3d/g3d_ResShape.h>

#include "gsys/gsysModelResource.h"

namespace gsys {

// NON_MATCHING: the colour of the default area environments is loaded from a constant pool by the
// original but folded into immediate values here, and the adjacent zero-initialisations of the
// area environment containers are coalesced into wider stores; the fields and values are the same.
ModelSceneAreaEnv::ModelSceneAreaEnv() {
    mModelResource = nullptr;
    mResModel = nullptr;
    mOwnedBuffer = nullptr;
    mLineWidth = 1.0f;
    mFlags = 0x30000;
    mAreaEnvGetter = nullptr;

    for (s32 i = 0; i < 5; ++i)
        mPrincipalIndex[i] = -1;

    mVirtualDistance = 100.0f;

    for (s32 i = 0; i < 2; ++i) {
        AreaEnv& env = mDefaultAreaEnv[i];
        for (s32 j = 0; j < 5; ++j)
            env.mPrincipalIndex[j] = -1;
        env.mMaterialIndex = -1;
        env.mFlags = 7;
        env.mColor = sead::Color4f(1.0f, 1.0f, 1.0f, 1.0f);
        env.mExposure = 0.0f;
    }

    mAreaEnvNum = 0;
    mAreaEnvSetNum = 0;
    mAreaEnv = nullptr;

    mExposureEnable = false;
    mShaderProgram = nullptr;
}

ModelSceneAreaEnv::~ModelSceneAreaEnv() {
    mResModel = nullptr;

    if (mModelResource) {
        ModelResource::destroy(mModelResource);
        mModelResource = nullptr;
    }

    if (mFlags & 1) {
        if (mOwnedBuffer)
            operator delete(mOwnedBuffer);
        mOwnedBuffer = nullptr;
    }

    for (s32 i = 0; i < 5; ++i)
        mPrincipalIndex[i] = -1;

    mVertexAttribute.cleanUp();

    if (mAreaEnv) {
        delete[] mAreaEnv;
        mAreaEnv = nullptr;
        mAreaEnvNum = 0;
        mAreaEnvSetNum = 0;
    }
    mShapeEnv.freeBuffer();
    mShapeWorkList.freeBuffer();
}

const ModelSceneAreaEnv::AreaEnv* ModelSceneAreaEnv::getAreaEnv(u32 index, u32 view) const {
    const u32 set = (mAreaEnv[s32(index)].mFlags & 2) ? 0 : view;
    return &mAreaEnv[s32(set * mAreaEnvNum + index)];
}

const ModelSceneAreaEnv::AreaEnv* ModelSceneAreaEnv::getDefaultAreaEnv(u32 index) const {
    return &mDefaultAreaEnv[(mDefaultAreaEnv[0].mFlags & 2) ? 0 : index];
}

// NON_MATCHING: the address of sample_pos is formed in each dispatch branch rather than
// once before choosing the axis-aligned or oriented box test.
bool ModelSceneAreaEnv::getEnv(PositionEnv* env, const sead::Vector3f& pos,
                               const sead::Vector3f& dir) const {
    const sead::Vector3f sample_pos = dir * mVirtualDistance + pos;
    return getEnv(env, sample_pos);
}

bool ModelSceneAreaEnv::getEnv(PositionEnv* env, const sead::Vector3f& pos) const {
    if (!mResModel || !(mFlags & 0x10000))
        return false;
    if (mFlags & 0x20000)
        return getEnvOBB(env, pos);
    return getEnvAABB(env, pos);
}

// NON_MATCHING: the compiler computes all three local coordinates before the bounds tests
// and uses different loop bounds for the inlined bidirectional sort and material scan.
bool ModelSceneAreaEnv::getEnvOBB(PositionEnv* env, const sead::Vector3f& pos) const {
    ShapeWorkList* hits = mShapeWorkList.get(sead::CoreInfo::getCurrentCoreId());
    hits->clear();
    const s32 num_shapes = mResModel->mShapeCount;
    for (s32 i = 0; i < num_shapes; ++i) {
        const ShapeEnv& shape = mShapeEnv[i];
        const auto local = shape.mInvMtx * pos;
        const f32 x = sead::Mathf::abs(local.x);
        const f32 z = sead::Mathf::abs(local.z);
        const f32 y = sead::Mathf::abs(local.y);
        if (x > shape.mSize.x || z > shape.mSize.z || y > shape.mSize.y)
            continue;

        // The nearest face determines the distance inside this box.
        ShapeHit* hit = hits->emplaceBack();
        hit->mShapeIndex = i;
        hit->mDistance = sead::Mathf::min(sead::Mathf::min(shape.mSize.x - x, shape.mSize.y - y),
                                          shape.mSize.z - z);
    }
    if (hits->size() == 0)
        return false;

    hits->sort([](const ShapeHit* a, const ShapeHit* b) {
        if (a->mDistance < b->mDistance)
            return -1;
        return a->mDistance > b->mDistance ? 1 : 0;
    });

    auto it = hits->begin();
    const f32 distance = it->mDistance;
    const s32 material = mResModel->mShapes[it->mShapeIndex].mMaterialIndex;
    env->mAreaEnvIndex0 = material;
    env->mAreaEnvIndex1 = material;
    env->mBlend = 0.0f;
    // Shapes using the same material represent the same area environment.
    for (++it; it != hits->end(); ++it) {
        const s32 other = mResModel->mShapes[it->mShapeIndex].mMaterialIndex;
        if (other != material) {
            env->mAreaEnvIndex0 = other;
            env->mBlend = distance / (distance + it->mDistance + 0.00001f);
            break;
        }
    }
    return true;
}

}  // namespace gsys
