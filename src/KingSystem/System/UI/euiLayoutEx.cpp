#include "KingSystem/System/UI/euiLayoutEx.h"

#include <cstring>
#include <devenv/seadEnvUtil.h>
#include <math/seadMathCalcCommon.h>
#include <new>
#include <nn/ui2d/ui2d_ResExtUserData.h>

#include "KingSystem/System/UI/euiBoxCursorNode.h"
#include "KingSystem/System/UI/euiCapturePane.h"
#include "KingSystem/System/UI/euiPartsEx.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"
#include "KingSystem/System/UI/ui2dPaneView.h"
#include "KingSystem/System/UI/ui2dResExtUserDataList.h"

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

// NON_MATCHING: codegen only. The compiler also zeroes the trailing padding of the
// value-initialised context, so a few more bytes are cleared than in the original; the calls and
// the logic match.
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

// NON_MATCHING: the compiler scales the table index into the load instead of computing it
// separately; the angle that is returned is identical.
f32 GetRadAngleOfDirection(Direction direction) {
    switch (direction) {
    case Direction::Up:
        return sead::Mathf::pi() / 2;
    case Direction::Down:
        return sead::Mathf::pi() * 1.5f;
    case Direction::Left:
        return sead::Mathf::pi();
    default:
        return 0.0f;
    }
}

const nn::ui2d::ResExtUserData* FindExtUserDataFromList(const nn::ui2d::ResExtUserDataList* list,
                                                        const char* name) {
    if (list == nullptr || list->mCount == 0)
        return nullptr;

    const nn::ui2d::ResExtUserData* data = list->mData;
    const u64 count = list->mCount;
    for (u64 i = 0; i < count; ++i) {
        const char* entry_name = data->nameOffset != 0 ?
                                     reinterpret_cast<const char*>(data) + data->nameOffset :
                                     nullptr;
        if (std::strcmp(name, entry_name) == 0)
            return data;
        data = reinterpret_cast<const nn::ui2d::ResExtUserData*>(reinterpret_cast<const u8*>(data) +
                                                                 sizeof(nn::ui2d::ResExtUserData));
    }
    return nullptr;
}

void IteratePaneForRequestCapture(nn::ui2d::Pane* pane) {
    if (nn::ui2d::DynamicCastMaybe<CapturePane*>(pane) != nullptr)
        reinterpret_cast<nn::ui2d::PaneView*>(pane)->mRequestCapture = 1;

    auto* view = reinterpret_cast<nn::ui2d::PaneView*>(pane);
    for (nn::ui2d::Pane& child : view->mChildList)
        IteratePaneForRequestCapture(&child);
}

// NON_MATCHING: the compiler inlines PartsEx::GetRuntimeTypeInfoStatic here instead of calling it
// out of line as the original does; the layout that is set up and the traversal are identical.
void IteratePaneForSetupPaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout) {
    if (auto* parts = nn::ui2d::DynamicCastMaybe<PartsEx*>(pane))
        layout = parts->mLayout;

    SetupCapturePaneAfterBuild(pane, layout);

    auto* view = reinterpret_cast<nn::ui2d::PaneView*>(pane);
    for (nn::ui2d::Pane& child : view->mChildList)
        IteratePaneForSetupPaneAfterBuild(&child, layout);
}

}  // namespace eui
