#include "KingSystem/System/UI/euiLayoutEx.h"

#include <cstring>
#include <devenv/seadEnvUtil.h>
#include <math/seadMathCalcCommon.h>
#include <new>
#include <nn/ui2d/ui2d_DynamicCast.h>
#include <nn/ui2d/ui2d_Group.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>

#include "KingSystem/System/UI/euiAlignPane.h"
#include "KingSystem/System/UI/euiBoundingEx.h"
#include "KingSystem/System/UI/euiBoxCursorNode.h"
#include "KingSystem/System/UI/euiCapturePane.h"
#include "KingSystem/System/UI/euiDynamicCapturePane.h"
#include "KingSystem/System/UI/euiDynamicCaptureUsePictureEx.h"
#include "KingSystem/System/UI/euiDynamicCaptureUseWindowEx.h"
#include "KingSystem/System/UI/euiMassDrawPane.h"
#include "KingSystem/System/UI/euiMultiFilterPictureEx.h"
#include "KingSystem/System/UI/euiMultiFilterWindowEx.h"
#include "KingSystem/System/UI/euiPartsEx.h"
#include "KingSystem/System/UI/euiPictureEx.h"
#include "KingSystem/System/UI/euiRootPane.h"
#include "KingSystem/System/UI/euiScalableFontTextBoxEx.h"
#include "KingSystem/System/UI/euiScissorPane.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiTextBoxEx.h"
#include "KingSystem/System/UI/euiWindowEx.h"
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

void IteratePaneForSetupPaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout) {
    if (auto* parts = nn::ui2d::DynamicCastMaybe<PartsEx*>(pane))
        layout = parts->mLayout;

    SetupCapturePaneAfterBuild(pane, layout);

    auto* view = reinterpret_cast<nn::ui2d::PaneView*>(pane);
    for (nn::ui2d::Pane& child : view->mChildList)
        IteratePaneForSetupPaneAfterBuild(&child, layout);
}

// NON_MATCHING: codegen only. The compiler calls the child list iterator helpers out of line and
// constructs the BoundingEx copy inline (calling the base copy constructor) instead of calling
// BoundingEx's copy constructor; the same panes are cloned and attached in the same order.
nn::ui2d::Pane* ClonePaneTree(const nn::ui2d::Pane* pane, LayoutEx* layout, bool root) {
    nn::ui2d::Pane* clone = nullptr;

    if (auto* p = nn::ui2d::DynamicCast<const CapturePane*>(pane)) {
        clone =
            static_cast<CapturePane*>(nn::ui2d::Layout::AllocateMemory(sizeof(CapturePane), 0x10));
        if (clone != nullptr)
            new (clone) CapturePane(*p, layout);
    } else if (auto* p = nn::ui2d::DynamicCast<const DynamicCapturePane*>(pane)) {
        clone = static_cast<DynamicCapturePane*>(
            nn::ui2d::Layout::AllocateMemory(sizeof(DynamicCapturePane), 0x10));
        if (clone != nullptr)
            new (clone) DynamicCapturePane(*p, layout);
    } else if (auto* p = nn::ui2d::DynamicCast<const ScissorPane*>(pane)) {
        clone =
            static_cast<ScissorPane*>(nn::ui2d::Layout::AllocateMemory(sizeof(ScissorPane), 0x10));
        if (clone != nullptr)
            new (clone) ScissorPane(*p);
    } else if (auto* p = nn::ui2d::DynamicCast<const MassDrawPane*>(pane)) {
        clone = static_cast<MassDrawPane*>(
            nn::ui2d::Layout::AllocateMemory(sizeof(MassDrawPane), 0x10));
        if (clone != nullptr)
            new (clone) MassDrawPane(*p);
    } else if (auto* p = nn::ui2d::DynamicCast<const MultiFilterPictureEx*>(pane)) {
        clone = static_cast<MultiFilterPictureEx*>(
            nn::ui2d::Layout::AllocateMemory(sizeof(MultiFilterPictureEx), 0x10));
        if (clone != nullptr)
            new (clone) MultiFilterPictureEx(*p, layout);
    } else if (auto* p = nn::ui2d::DynamicCast<const MultiFilterWindowEx*>(pane)) {
        clone = static_cast<MultiFilterWindowEx*>(
            nn::ui2d::Layout::AllocateMemory(sizeof(MultiFilterWindowEx), 0x10));
        if (clone != nullptr)
            new (clone) MultiFilterWindowEx(*p, layout);
    } else if (auto* p = nn::ui2d::DynamicCast<const DynamicCaptureUsePictureEx*>(pane)) {
        clone = static_cast<DynamicCaptureUsePictureEx*>(
            nn::ui2d::Layout::AllocateMemory(sizeof(DynamicCaptureUsePictureEx), 0x10));
        if (clone != nullptr)
            new (clone) DynamicCaptureUsePictureEx(*p);
    } else if (auto* p = nn::ui2d::DynamicCast<const DynamicCaptureUseWindowEx*>(pane)) {
        clone = static_cast<DynamicCaptureUseWindowEx*>(
            nn::ui2d::Layout::AllocateMemory(sizeof(DynamicCaptureUseWindowEx), 0x10));
        if (clone != nullptr)
            new (clone) DynamicCaptureUseWindowEx(*p);
    } else if (auto* p = nn::ui2d::DynamicCast<const ScalableFontTextBoxEx*>(pane)) {
        clone = static_cast<ScalableFontTextBoxEx*>(
            nn::ui2d::Layout::AllocateMemory(sizeof(ScalableFontTextBoxEx), 0x10));
        if (clone != nullptr)
            new (clone) ScalableFontTextBoxEx(*p, layout);
    } else if (auto* p = nn::ui2d::DynamicCast<const PictureEx*>(pane)) {
        clone = static_cast<PictureEx*>(nn::ui2d::Layout::AllocateMemory(sizeof(PictureEx), 0x10));
        if (clone != nullptr)
            new (clone) PictureEx(*p);
    } else if (auto* p = nn::ui2d::DynamicCast<const WindowEx*>(pane)) {
        clone = static_cast<WindowEx*>(nn::ui2d::Layout::AllocateMemory(sizeof(WindowEx), 0x10));
        if (clone != nullptr)
            new (clone) WindowEx(*p);
    } else if (auto* p = nn::ui2d::DynamicCast<const TextBoxEx*>(pane)) {
        clone = static_cast<TextBoxEx*>(nn::ui2d::Layout::AllocateMemory(sizeof(TextBoxEx), 0x10));
        if (clone != nullptr)
            new (clone) TextBoxEx(*p, layout);
    } else if (auto* p = nn::ui2d::DynamicCast<const BoundingEx*>(pane)) {
        clone =
            static_cast<BoundingEx*>(nn::ui2d::Layout::AllocateMemory(sizeof(BoundingEx), 0x10));
        if (clone != nullptr)
            new (clone) BoundingEx(*p);
    } else if (auto* p = nn::ui2d::DynamicCast<const PartsEx*>(pane)) {
        if (!root) {
            LayoutEx* layout_copy = new (nn::ui2d::Layout::AllocateMemory(sizeof(LayoutEx), 0x10))
                LayoutEx(*p->mLayout, p->GetName(), layout);
            PartsEx* parts = nn::ui2d::DynamicCast<PartsEx*>(layout_copy->GetPane());
            parts->mLayout = layout_copy;
            parts = static_cast<PartsEx*>(layout_copy->GetPane());
            return parts;
        }

        clone = static_cast<PartsEx*>(nn::ui2d::Layout::AllocateMemory(sizeof(PartsEx), 0x10));
        if (clone != nullptr)
            new (clone) PartsEx(*p);
        static_cast<PartsEx*>(clone)->mLayout = layout;
        layout->SetPane(clone);
    } else if (auto* p = nn::ui2d::DynamicCast<const AlignPane*>(pane)) {
        clone = static_cast<AlignPane*>(nn::ui2d::Layout::AllocateMemory(sizeof(AlignPane), 0x10));
        if (clone != nullptr)
            new (clone) AlignPane(*p, layout);
    } else if (auto* p = nn::ui2d::DynamicCast<const RootPane*>(pane)) {
        clone = static_cast<RootPane*>(nn::ui2d::Layout::AllocateMemory(sizeof(RootPane), 0x10));
        if (clone != nullptr)
            new (clone) RootPane(*p, layout);
    } else {
        clone = static_cast<nn::ui2d::Pane*>(
            nn::ui2d::Layout::AllocateMemory(sizeof(nn::ui2d::Pane), 0x10));
        if (clone != nullptr)
            new (clone) nn::ui2d::Pane(*pane);
    }

    auto* view = reinterpret_cast<const nn::ui2d::PaneView*>(pane);
    for (const nn::ui2d::Pane& child : view->mChildList)
        clone->AppendChild(ClonePaneTree(&child, layout, false));

    return clone;
}

// NON_MATCHING: codegen only. The compiler calls the pane list iterator helpers out of line
// instead of walking the list directly; the same panes are looked up by name and appended.
nn::ui2d::Group* CloneGroup(const nn::ui2d::Group& group, nn::ui2d::Pane* pane) {
    nn::ui2d::Group* clone =
        static_cast<nn::ui2d::Group*>(nn::ui2d::Layout::AllocateMemory(sizeof(nn::ui2d::Group), 4));
    if (clone != nullptr)
        new (clone) nn::ui2d::Group(group.GetName());

    for (const nn::ui2d::Group::PaneNode& node : group.mPaneList) {
        nn::ui2d::Pane* found = pane->FindPaneByName(node.mPane->GetName(), true);
        clone->AppendPane(found);
    }

    return clone;
}

}  // namespace eui
