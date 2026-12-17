#include <gsys/gsysModelSceneAreaEnv.h>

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
    mShapeEnvNum = 0;
    mShapeEnv = nullptr;
    mShapeWorkListNum = 0;
    mShapeWorkList = nullptr;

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
    if (mShapeEnv) {
        delete[] mShapeEnv;
        mShapeEnv = nullptr;
        mShapeEnvNum = 0;
    }
    if (mShapeWorkList) {
        delete[] mShapeWorkList;
        mShapeWorkList = nullptr;
        mShapeWorkListNum = 0;
    }
}

}  // namespace gsys
