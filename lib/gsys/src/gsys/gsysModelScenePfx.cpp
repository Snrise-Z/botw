#include <gsys/gsysModelScenePfx.h>

#include <pfx/aglpfxColorCorrection.h>
#include <pfx/aglpfxHDRCompose.h>
#include <postfx/aglAutoExposure.h>
#include <postfx/aglBloom.h>
#include <postfx/aglDepthOfField.h>
#include <postfx/aglFlareFilter.h>
#include <postfx/aglGlareFilter.h>

#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelSceneContext.h"

namespace gsys {

ModelScenePfx::CreateArg::CreateArg() : mNumViews(1) {}

ModelScenePfx::ModelScenePfx()
    : mBloomDrawFlags(1), mHDRComposeFlags(0), mBloom(nullptr), mDepthOfField(nullptr),
      mAutoExposure(nullptr), mColorCorrection(nullptr), mGlareFilter(nullptr),
      mFlareFilter(nullptr), mHDRCompose(nullptr) {}

// NON_MATCHING: agl::pfx::AutoExposure is modelled without the polymorphic base it has in the
// original, so its destructor is not virtual here and this delete compiles to a direct call
// instead of a virtual dispatch; every other member is deleted identically.
ModelScenePfx::~ModelScenePfx() {
    if (mGlareFilter != nullptr) {
        delete mGlareFilter;
        mGlareFilter = nullptr;
    }

    if (mFlareFilter != nullptr) {
        delete mFlareFilter;
        mFlareFilter = nullptr;
    }

    if (mBloom != nullptr) {
        delete mBloom;
        mBloom = nullptr;
    }

    if (mDepthOfField != nullptr) {
        delete mDepthOfField;
        mDepthOfField = nullptr;
    }

    if (mColorCorrection != nullptr) {
        delete mColorCorrection;
        mColorCorrection = nullptr;
    }

    if (mHDRCompose != nullptr) {
        delete mHDRCompose;
        mHDRCompose = nullptr;
    }

    if (mAutoExposure != nullptr) {
        delete mAutoExposure;
        mAutoExposure = nullptr;
    }
}

bool ModelScenePfx::isHDRComposeEnabled() const {
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::HDR))
        return false;

    return mHDRCompose != nullptr;
}

bool ModelScenePfx::isColorCorrectionEnabled() const {
    if (mColorCorrection == nullptr)
        return false;

    return mConfig->isFeatureEnabled(ModelSceneConfig::Feature::ColorCorrection);
}

void ModelScenePfx::drawHDRCompose(agl::DrawContext* draw_context, const ModelSceneContext& context,
                                   const agl::TextureData& texture,
                                   const agl::TextureSampler* sampler0,
                                   const agl::TextureSampler* sampler1,
                                   const agl::TextureSampler* sampler2,
                                   const agl::RenderBuffer& render_buffer,
                                   const sead::Viewport& viewport) const {
    agl::pfx::HDRCompose* hdr_compose = mHDRCompose;
    if (mHDRComposeReplacer && (mHDRComposeFlags & 1) == 0) {
        HDRComposeReplacerArg arg;
        arg.mContext = &context;
        arg.mTexture = &texture;
        arg.mSampler0 = sampler0;
        arg.mSampler1 = sampler1;
        arg.mSampler2 = sampler2;
        arg.mRenderBuffer = &render_buffer;
        arg.mViewport = &viewport;
        arg.mBloomSampler = (hdr_compose->mFlags & agl::pfx::HDRCompose::cFlagBloom) != 0 ?
                                hdr_compose->mContexts[context.mViewIndex].mBloomSampler :
                                nullptr;
        arg.mColorCorrectionTableSampler =
            (hdr_compose->mFlags & agl::pfx::HDRCompose::cFlagColorCorrection) != 0 ?
                hdr_compose->mContexts[context.mViewIndex].mColorCorrectionTableSampler :
                nullptr;
        arg.mColorCorrectionCoeff =
            hdr_compose->mContexts[context.mViewIndex].mColorCorrectionCoeff;
        arg.mIsAlternateVariation =
            (hdr_compose->mFlags & agl::pfx::HDRCompose::cFlagAlternateVariation) != 0;

        mHDRComposeReplacer(draw_context, arg);
    } else {
        hdr_compose->draw(draw_context, context.mViewIndex, render_buffer, viewport, texture);
    }
}

void ModelScenePfx::attachHostIO(sead::hostio::Node*) {}

}  // namespace gsys
