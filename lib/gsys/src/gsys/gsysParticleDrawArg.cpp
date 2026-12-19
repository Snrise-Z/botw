#include "gsys/gsysParticleDrawArg.h"

#include <mc/seadCoreInfo.h>

#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "gsys/gsysParticleMgr.h"
#include "gsys/gsysParticleSystemCoreState.h"

namespace gsys {

namespace {

/// Returns the per-core render state of the particle system for the given core.
ParticleSystemCoreState* getCoreState(nn::vfx::System* system, s32 core) {
    return reinterpret_cast<ParticleSystemCoreState*>(system->mCoreStates) + core;
}

/// Sets the sampler state the water and metaball passes read their textures with: linear filtering
/// fixed to the first mip level.
void initializeSampler(agl::TextureSampler& sampler) {
    sampler.mSamplerObject.mMagFilter = 1;
    sampler.mSamplerObject.mMinFilter = 1;
    sampler.mSamplerObject.mMipFilter = 0;
    sampler.setDirtyFlag(4);

    sampler.mSamplerObject.mLodClampMin = 0.0f;
    sampler.setDirtyFlag(8);
    sampler.mSamplerObject.mLodClampMax = 0.0f;
    sampler.setDirtyFlag(8);
}

}  // namespace

// NON_MATCHING: only instruction selection and scheduling differ: the scratch region is filled with
// two differently unrolled loops, the leading pointer block is zeroed with a memset instead of
// paired stores, and the first fill loop runs after the subobject constructors instead of before
// them. The values written are identical.
ParticleDrawArg::ParticleDrawArg(s32 view_index) {
    mParticleTexture0 = nullptr;
    mParticleTexture1 = nullptr;
    mParticleTexture2 = nullptr;

    for (s32 i = 0; i < 13; i++)
        mLightMapSamplers[i] = nullptr;

    mViewMatrix = sead::Matrix34f::zero;
    mInvViewMatrix = sead::Matrix34f::zero;
    mCameraPosition = sead::Vector3f::zero;
    mCameraDirection = sead::Vector3f::zero;

    for (s32 i = 0; i < 0x40; i++)
        mPlaneData[i] = sead::Vector4f(0.0f, 0.0f, 0.0f, 1.0f);

    mAlphaTestPass = PtclAOnlyPassType::Opa;

    mViewIndex = view_index;
    mLayer = nullptr;
    mDepthScale = 1.0f;
    mParticleGroupCount = 0;
    mNear = 0.0f;
    mFar = 1.0f;

    mZFog = nullptr;
    mYFog = nullptr;
    mShadow = nullptr;
    mFx = nullptr;

    mShaderType = ParticleShaderType::Normal;
    mShaderMode = 0;

    for (s32 i = 0; i < 0x40; i++)
        mPlaneData[i] = sead::Vector4f::ones;

    initializeSampler(mWaterPostSampler);

    mWaterBuffer.setRenderTargetColor(0, &mWaterColor);
    mWaterTexture = nullptr;
    initializeSampler(mWaterSampler);

    mMetaballBufferA.setRenderTargetColor(0, &mMetaballColorA);
    mMetaballTextureA = nullptr;
    initializeSampler(mMetaballSamplerA);

    mMetaballBufferB.setRenderTargetColor(0, &mMetaballColorB);
    mMetaballTextureB = nullptr;

    mRenderContext = nullptr;
    mScene = nullptr;
    mRenderContextSub = nullptr;

    mFrustumCulling = nullptr;
    mFrustumIndex = -1;
}

ParticleDrawArg::~ParticleDrawArg() {
    sead::ptcl::PtclSystem* const system = ParticleMgr::instance()->mPtclSystem;

    s32 core = sead::CoreInfo::getCurrentCoreId();
    if (system->GetCoreCount() > core)
        getCoreState(system, core)->mTexture0 = static_cast<u64>(-1);

    core = sead::CoreInfo::getCurrentCoreId();
    if (system->GetCoreCount() > core)
        getCoreState(system, core)->mTexture1 = static_cast<u64>(-1);

    // The original resets the second texture slot twice; keep the duplicate so the stores match.
    core = sead::CoreInfo::getCurrentCoreId();
    if (system->GetCoreCount() > core)
        getCoreState(system, core)->mTexture1 = static_cast<u64>(-1);
}

void ParticleDrawArg::applySystem(sead::ptcl::PtclSystem* system) {
    if (mParticleTexture0 != nullptr) {
        const auto* texture =
            static_cast<const agl::TextureDataAccessor*>(&mParticleTexture0->getTextureData());
        texture->mTexture.setReference_();

        const u32 texture_id = texture->mImageByteSize;
        const s32 core = sead::CoreInfo::getCurrentCoreId();
        if (system->GetCoreCount() > core)
            getCoreState(system, core)->mTexture0 = texture_id;
    }

    if (mParticleTexture1 != nullptr) {
        const auto* texture =
            static_cast<const agl::TextureDataAccessor*>(&mParticleTexture1->getTextureData());
        texture->mTexture.setReference_();

        const u32 texture_id = texture->mImageByteSize;
        const s32 core = sead::CoreInfo::getCurrentCoreId();
        if (system->GetCoreCount() > core)
            getCoreState(system, core)->mTexture1 = texture_id;
    }
}

void ParticleDrawArg::addParticleGroup(s32 group) {
    mParticleGroupList[mParticleGroupCount] = group;
    mParticleGroupCount += 1;

    if (static_cast<u32>(group) > 0x3f)
        return;

    ParticleMgr* mgr = ParticleMgr::instance();
    const u32 bit = 1u << (group & 0x1f);
    mgr->mParticleGroupMask[group >> 5] |= bit;
}

void ParticleDrawArg::clearParticleGroup() {
    mParticleGroupCount = 0;
}

// setZFog/setYFog are postponed because agl::env::Fog's mStart/mEnd parameters are private and
// have no public accessor; the disassembly only reads their values.

}  // namespace gsys
