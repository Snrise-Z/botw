#include "KingSystem/System/UI/euiLayoutEx.h"

#include <devenv/seadEnvUtil.h>
#include <new>

#include "KingSystem/System/UI/ArcResourceMgrEui.h"
#include "KingSystem/System/UI/euiMultiArcResourceAccessor.h"
#include "KingSystem/System/UI/euiPartsEx.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"
#include "nn/ui2d/ui2d_BuildArgSet.h"

namespace eui {

Animator* LayoutEx::createAnimatorAuto(const char* name, bool make_active) {
    return tryCreateAnimatorAuto(name, make_active);
}

Animator* LayoutEx::tryCreateAnimatorAutoWithWarning(const char* name, bool make_active) {
    return tryCreateAnimatorAuto(name, make_active);
}

LayoutEx::LayoutEx(Screen* screen)
    : nn::ui2d::Layout(), mAnimatorIn(nullptr), mAnimatorOut(nullptr), mAnimatorLoop(nullptr),
      mAnimatorTvDrc(nullptr), mScreen(screen), mParentLayout(nullptr), mFlags(0), mAnimState(2) {}

LayoutEx::~LayoutEx() {}

void LayoutEx::CalculateImpl(nn::ui2d::DrawInfo& draw_info, bool arg) {
    if (mPane == nullptr)
        return;

    nn::ui2d::Pane::CalculateContext context;
    context.Set(draw_info, this);
    draw_info.mLayout = this;
    mPane->Calculate(draw_info, context, arg);
    draw_info.mLayout = nullptr;
}

bool LayoutEx::BuildImpl(nn::ui2d::BuildResultInformation* info, nn::gfx::Device* device,
                         const void* res, nn::ui2d::ResourceAccessor* accessor,
                         const nn::ui2d::BuildArgSet& args,
                         const nn::ui2d::Layout::PartsBuildDataSet* data_set) {
    const bool built = nn::ui2d::Layout::BuildImpl(info, device, res, accessor, args, data_set);
    if (built)
        doInitializeDefalutAnimator_();
    return built;
}

void LayoutEx::afterBuildPane_(nn::ui2d::Pane* pane, const nn::ui2d::BuildArgSet& args) {}

// NON_MATCHING: purely codegen differences; the logic is identical. The compiler materialises the
// defaulted second argument of ArcResourceMgr::findArcResource before the virtual call.
bool LayoutEx::attachPartsLayoutArchive_(const sead::SafeStringBase<char>& name) {
    MultiArcResourceAccessor* accessor =
        nn::ui2d::DynamicCastMaybe<MultiArcResourceAccessor*, nn::ui2d::ResourceAccessor>(
            mResourceAccessor);
    if (accessor == nullptr)
        return true;

    const ArcResourceMgr::ArcResource* res = accessor->mArcResourceMgr->findArcResource(name);
    if (res == nullptr)
        return false;

    if (accessor->isArchiveAttached(res->mData))
        return true;

    accessor->attachArchive(res->mData, static_cast<nn::gfx::ResTextureFile*>(res->mFile));
    return true;
}

LayoutEx* LayoutEx::BuildPartsLayout(nn::ui2d::BuildResultInformation* info,
                                     nn::gfx::Device* device, const char* name,
                                     const nn::ui2d::Layout::PartsBuildDataSet& data_set,
                                     const nn::ui2d::BuildArgSet& args) {
    LayoutEx* parent = static_cast<LayoutEx*>(args.mLayout);
    if (parent->mScreen != nullptr) {
        name = parent->mScreen->replacePartsLayoutName(
            name, static_cast<PartsEx*>(data_set.mPartsPane), parent);
    }

    attachPartsLayoutArchive_(sead::SafeStringBase<char>(name));

    const void* resource = GetLayoutResourceData(name);
    LayoutEx* layout = doCreatePartsLayout_(name, data_set, args);
    layout->mParentLayout = this;
    layout->BuildImpl(info, device, resource, mResourceAccessor, args, &data_set);
    return layout;
}

LayoutEx* LayoutEx::doCreatePartsLayout_(const char* name,
                                         const nn::ui2d::Layout::PartsBuildDataSet& data_set,
                                         const nn::ui2d::BuildArgSet& args) {
    Screen* screen = mScreen;
    auto* layout = static_cast<LayoutEx*>(nn::ui2d::Layout::AllocateMemory(sizeof(LayoutEx), 4));
    if (layout != nullptr)
        new (layout) LayoutEx(screen);
    return layout;
}

// NON_MATCHING: purely codegen differences; the logic is identical. The compiler spills the region
// value to the stack in a different branch and allocates a few registers differently.
void LayoutEx::doInitializeDefalutAnimator_() {
    if (GetAnimResourceData("In") != nullptr) {
        Animator* animator = tryCreateAnimatorAuto("In", mScreen != nullptr);
        mAnimatorIn = animator;
        if (animator != nullptr) {
            animator->mFlags &= ~Animator::Flag_SoundLink;
            mAnimState = 0;
        }
    }

    if (GetAnimResourceData("Out") != nullptr) {
        Animator* animator = tryCreateAnimatorAuto("Out", false);
        mAnimatorOut = animator;
        if (animator != nullptr)
            animator->mFlags &= ~Animator::Flag_SoundLink;
    }

    Animator* loop = nullptr;
    if (GetAnimResourceData("LoopRandom") != nullptr) {
        loop = tryCreateAnimatorAuto("LoopRandom", false);
        mAnimatorLoop = loop;
        mFlags |= Flag_LoopRandom;
    } else if (GetAnimResourceData("Loop") != nullptr) {
        loop = tryCreateAnimatorAuto("Loop", false);
        mAnimatorLoop = loop;
    } else {
        loop = mAnimatorLoop;
    }
    if (loop != nullptr)
        loop->mFlags &= ~Animator::Flag_SoundLink;

    if (GetAnimResourceData("TvDrc") != nullptr) {
        Animator* animator = tryCreateAnimatorAuto("TvDrc", false);
        mAnimatorTvDrc = animator;
        if (animator != nullptr) {
            animator->mFlags &= ~Animator::Flag_SoundLink;
            animator->Stop(mScreen != nullptr ? static_cast<f32>(mScreen->getDrawTarget()) : 0.0f);
        }
    }

    if (GetAnimResourceData("RegionType") != nullptr) {
        Animator* animator = tryCreateAnimatorAuto("RegionType", false);
        if (animator != nullptr) {
            animator->mFlags &= ~Animator::Flag_SoundLink;
            if (mScreen != nullptr) {
                animator->Stop(static_cast<f32>(sead::EnvUtil::getRegion()));
                animator->Animate();
            }
        }
    } else if (GetAnimResourceData("RegionLanguageType") != nullptr) {
        Animator* animator = tryCreateAnimatorAuto("RegionLanguageType", false);
        if (animator != nullptr) {
            animator->mFlags &= ~Animator::Flag_SoundLink;
            if (mScreen != nullptr) {
                animator->Stop(static_cast<f32>(sead::EnvUtil::getRegionLanguage()));
                animator->Animate();
            }
        }
    }
}

}  // namespace eui
