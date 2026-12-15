#include "KingSystem/System/UI/euiLayoutEx.h"

#include <cstring>
#include <devenv/seadEnvUtil.h>
#include <math/seadMathCalcCommon.h>
#include <new>
#include <nn/ui2d/ui2d_PaneView.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include <prim/seadSafeString.h>

#include "KingSystem/System/UI/euiCapturePane.h"
#include "KingSystem/System/UI/euiDynamicCaptureUsePictureEx.h"
#include "KingSystem/System/UI/euiDynamicCaptureUseWindowEx.h"
#include "KingSystem/System/UI/euiMultiFilterMaterial.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiTextBoxEx.h"
#include "KingSystem/System/UI/euiWindowEx.h"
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

// NON_MATCHING: the compiler reorders the absolute-value and base-position adjustments and keeps
// the adjusted coordinates in integer registers; the resulting box is identical.
void CalcPaneBoundBox(sead::BoundBox2<f32>* box, const nn::ui2d::Pane& pane) {
    const auto* view = reinterpret_cast<const nn::ui2d::PaneView*>(&pane);
    const f32 half_width = sead::Mathf::abs(pane.GetSize().width * pane.GetMtx().m[0][0]) * 0.5f;
    const f32 half_height = sead::Mathf::abs(pane.GetSize().height * pane.GetMtx().m[1][1]) * 0.5f;

    f32 x = pane.GetMtx().m[0][3];
    f32 y = pane.GetMtx().m[1][3];
    switch (view->mBasePosition & 0x3) {
    case 1:
        x += half_width;
        break;
    case 2:
        x -= half_width;
        break;
    default:
        break;
    }
    switch ((view->mBasePosition >> 2) & 0x3) {
    case 1:
        y -= half_height;
        break;
    case 2:
        y += half_height;
        break;
    default:
        break;
    }

    const sead::Vector2f min(x - half_width, y - half_height);
    const sead::Vector2f max(x + half_width, y + half_height);
    *box = sead::BoundBox2<f32>(min, max);
}

// NON_MATCHING: the pane type-cast helper is emitted as a separate function instead of being
// inlined, which also changes the floating-point register allocation; the sizes are identical.
void AdjustPaneSizeToTextSize(nn::ui2d::Pane* pane, LayoutEx* layout) {
    const nn::ui2d::ResExtUserData* on = pane->FindExtUserDataByName("AdjustToTextOn");
    if (on == nullptr)
        return;

    TextBoxEx* text_box = nn::ui2d::DynamicCastMaybe<TextBoxEx*>(
        layout->GetPane()->FindPaneByName(on->getData(), true));
    if (text_box == nullptr)
        return;

    f32 margin_x = 0.0f;
    f32 margin_y = 0.0f;
    bool no_margin_y = false;
    const nn::ui2d::ResExtUserData* margin = pane->FindExtUserDataByName("AdjustToTextMargin");
    if (margin != nullptr) {
        const f32* values = reinterpret_cast<const f32*>(margin->getData());
        margin_x = values[0];
        if (margin->dataLength >= 2)
            margin_y = values[1];
        else
            no_margin_y = true;
    }

    f32 min_width = 0.0f;
    f32 min_height = 0.0f;
    if (nn::ui2d::DynamicCastMaybe<WindowEx*>(pane) != nullptr) {
        const auto* window = reinterpret_cast<const nn::ui2d::Window*>(pane);
        min_width = window->mFrameLeft + window->mFrameRight;
        min_height = window->mFrameTop + window->mFrameBottom;
        if (window->mFrameType == 2)
            min_width = 2 * window->mFrameRight;
    }

    const nn::ui2d::ResExtUserData* min_size = pane->FindExtUserDataByName("AdjustToTextMinSize");
    if (min_size != nullptr && min_size->dataLength != 0) {
        const f32* values = reinterpret_cast<const f32*>(min_size->getData());
        min_width = sead::Mathf::max(min_width, values[0]);
        if (min_size->dataLength != 1)
            min_height = sead::Mathf::max(min_height, values[1]);
    }

    const nn::ui2d::Rect rect = text_box->GetTextDrawRect();
    f32 width = sead::Mathf::max(2 * margin_x + (rect.right - rect.left), min_width);
    f32 height;
    if (no_margin_y)
        height = pane->GetSize().height;
    else
        height = sead::Mathf::max(2 * margin_y + (rect.top - rect.bottom), min_height);

    pane->SetSize(nn::ui2d::Size{width, height});
    layout->mFlags |= LayoutEx::Flag_PaneSizeAdjusted;
}

// NON_MATCHING: the pane type-cast helper is emitted as a separate function instead of being
// inlined; the two panes are centered identically.
void CenteringPanePair(nn::ui2d::Pane* pane) {
    const nn::ui2d::ResExtUserData* left_data = pane->FindExtUserDataByName("CenteringPairLeft");
    if (left_data == nullptr)
        return;
    const nn::ui2d::ResExtUserData* right_data = pane->FindExtUserDataByName("CenteringPairRight");
    if (right_data == nullptr)
        return;

    nn::ui2d::Pane* left = pane->FindPaneByName(left_data->getData(), true);
    nn::ui2d::Pane* right = pane->FindPaneByName(right_data->getData(), true);
    if (left == nullptr || right == nullptr)
        return;

    f32 sign;
    nn::ui2d::Pane* other;
    nn::ui2d::TextBox* text_box;
    if (auto* box = nn::ui2d::DynamicCastMaybe<TextBoxEx*>(right)) {
        if ((box->GetBasePosition() & 0x3) != 1)
            return;
        sign = 1.0f;
        other = left;
        text_box = box;
    } else if (auto* box = nn::ui2d::DynamicCastMaybe<TextBoxEx*>(left)) {
        if ((box->GetBasePosition() & 0x3) != 2)
            return;
        sign = -1.0f;
        other = right;
        text_box = box;
    } else {
        return;
    }

    const nn::ui2d::ResExtUserData* margin_data =
        pane->FindExtUserDataByName("CenteringPairMargin");
    const f32 margin =
        margin_data != nullptr ? *reinterpret_cast<const f32*>(margin_data->getData()) : 0.0f;

    const nn::ui2d::Rect rect = text_box->GetTextDrawRect();
    const f32 text_width = rect.right - rect.left;
    const f32 other_width = other->GetSize().width;
    const f32 total = margin + (other_width + text_width);

    auto* other_view = reinterpret_cast<nn::ui2d::PaneView*>(other);
    other_view->mPosition.x = sign * (other_width - total) * 0.5f;
    other_view->mFlags |= 1 << nn::ui2d::PaneFlag_IsGlobalMatrixDirty;

    const f32 text_box_width = text_box->GetSize().width;
    auto* text_box_view = reinterpret_cast<nn::ui2d::PaneView*>(text_box);
    text_box_view->mPosition.x = sign * ((total + text_box_width) * 0.5f - text_width);
    text_box_view->mFlags |= 1 << nn::ui2d::PaneFlag_IsGlobalMatrixDirty;
}

// NON_MATCHING: the string temporaries around the path segment copy are elided, which shortens the
// function; the resolved pane and parts layout are identical.
nn::ui2d::Pane* FindPaneByPath(const char* path, LayoutEx* layout, LayoutEx** out_layout) {
    if (*path == '/') {
        while (layout->mParentLayout != nullptr)
            layout = layout->mParentLayout;
        ++path;
    }
    if (*path == '\0')
        return nullptr;

    while (true) {
        const char* end = path;
        while (*end != '\0' && *end != '/')
            ++end;

        sead::FixedSafeString<64> name;
        name.copy(sead::SafeString(path), static_cast<s32>(end - path));

        if (*end == '\0') {
            if (out_layout != nullptr)
                *out_layout = layout;
            return layout->GetPane()->FindPaneByName(name.cstr(), true);
        }

        if (name == sead::SafeString("..")) {
            layout = layout->mParentLayout;
            if (layout == nullptr)
                return nullptr;
        } else {
            layout = layout->findPartsLayout(name.cstr());
            if (layout == nullptr)
                return nullptr;
        }
        path = end + 1;
    }
}

// NON_MATCHING: the pane type-cast helper is emitted as a separate function instead of being
// inlined, and the material index comparison operands are swapped; the same textures are applied.
void ApplyCaptureUse(nn::ui2d::Pane* pane, LayoutEx* layout) {
    PictureEx* picture = nn::ui2d::DynamicCastMaybe<PictureEx*>(pane);
    WindowEx* window = nn::ui2d::DynamicCastMaybe<WindowEx*>(pane);
    if (picture == nullptr && window == nullptr)
        return;

    const nn::ui2d::ResExtUserData* name = pane->FindExtUserDataByName("CaptureUseName");
    const nn::ui2d::ResExtUserData* index_data = pane->FindExtUserDataByName("CaptureUseIndex");
    if (name == nullptr || index_data == nullptr)
        return;

    CapturePane* capture =
        nn::ui2d::DynamicCastMaybe<CapturePane*>(FindPaneByPath(name->getData(), layout, nullptr));
    if (capture == nullptr)
        return;

    const s32 index = *reinterpret_cast<const s32*>(index_data->getData());
    const u8 count = static_cast<u8>(pane->GetMaterialCount());
    for (u32 i = 0; i < count; ++i) {
        auto* material = reinterpret_cast<MultiFilterMaterial*>(pane->GetMaterial(i));
        if (index < static_cast<s32>(material->mTexMapCounts & 0x3))
            material->mTexMap[index].mTexture = &capture->mTextureInfo;
    }
}

// NON_MATCHING: the pane type-cast helper is emitted as a separate function instead of being
// inlined; the same capture is set up on the same materials.
void ApplyDynamicCaptureUse(nn::ui2d::Pane* pane, LayoutEx* layout) {
    PictureEx* picture = nn::ui2d::DynamicCastMaybe<PictureEx*>(pane);
    WindowEx* window = nn::ui2d::DynamicCastMaybe<WindowEx*>(pane);
    if (picture == nullptr && window == nullptr)
        return;

    const nn::ui2d::ResExtUserData* name = pane->FindExtUserDataByName("DynamicCaptureUseName");
    const nn::ui2d::ResExtUserData* index_data =
        pane->FindExtUserDataByName("DynamicCaptureUseIndex");
    if (name == nullptr || index_data == nullptr)
        return;

    DynamicCapturePane* capture = nn::ui2d::DynamicCastMaybe<DynamicCapturePane*>(
        FindPaneByPath(name->getData(), layout, nullptr));
    if (capture == nullptr)
        return;

    const u8 index = static_cast<u8>(*reinterpret_cast<const u32*>(index_data->getData()));
    if (picture != nullptr)
        static_cast<DynamicCaptureUsePictureEx*>(picture)->setupDynamicCapture(capture, index);
    else
        static_cast<DynamicCaptureUseWindowEx*>(window)->setupDynamicCapture(capture, index);
}

void IteratePaneForRequestCapture(nn::ui2d::Pane* pane) {
    if (nn::ui2d::DynamicCastMaybe<CapturePane*>(pane) != nullptr)
        reinterpret_cast<nn::ui2d::PaneView*>(pane)->mRequestCapture = 1;

    auto* view = reinterpret_cast<nn::ui2d::PaneView*>(pane);
    for (nn::ui2d::Pane& child : view->mChildList)
        IteratePaneForRequestCapture(&child);
}

}  // namespace eui
