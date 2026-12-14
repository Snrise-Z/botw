#include "KingSystem/System/UI/euiLayoutEx.h"

#include <devenv/seadEnvUtil.h>
#include <new>

#include <nn/ui2d/ui2d_LayoutResourceAccessorView.h>

#include "KingSystem/System/UI/ArcResourceMgrEui.h"
#include "KingSystem/System/UI/euiMultiArcResourceAccessor.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"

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

// NON_MATCHING: the library model of nn::ui2d::Pane::CalculateContext is eight bytes shorter than
// the original's (a trailing byte at 0x28 is not modelled), so the value-initialised context sits
// eight bytes further into the frame and fewer bytes are zeroed; the calls and the logic match.
void LayoutEx::CalculateImpl(nn::ui2d::DrawInfo& draw_info, bool arg) {
    if (GetPane() == nullptr)
        return;

    nn::ui2d::Pane::CalculateContext context = {};
    context.Set(draw_info, this);

    draw_info.mLayout = this;
    GetPane()->Calculate(draw_info, context, arg);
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

LayoutEx* LayoutEx::doCreatePartsLayout_(const char* name,
                                         const nn::ui2d::Layout::PartsBuildDataSet& data_set,
                                         const nn::ui2d::BuildArgSet& args) {
    Screen* screen = mScreen;
    LayoutEx* layout =
        static_cast<LayoutEx*>(nn::ui2d::Layout::AllocateMemory(sizeof(LayoutEx), 4));
    if (layout != nullptr)
        new (layout) LayoutEx(screen);
    return layout;
}

// NON_MATCHING: the compiler materialises the defaulted second argument of
// ArcResourceMgr::findArcResource before the virtual call; the calls and the logic are identical.
bool LayoutEx::attachPartsLayoutArchive_(const sead::SafeStringBase<char>& name) {
    auto* view = reinterpret_cast<nn::ui2d::LayoutResourceAccessorView*>(this);
    MultiArcResourceAccessor* accessor =
        nn::ui2d::DynamicCastMaybe<MultiArcResourceAccessor*, nn::ui2d::ResourceAccessor>(
            view->mResourceAccessor);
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
