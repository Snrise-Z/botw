#include "KingSystem/System/UI/euiLayoutEx.h"

#include <container/seadSafeArray.h>
#include <cstring>
#include <devenv/seadEnvUtil.h>
#include <gfx/nin/seadGraphicsNvn.h>
#include <gfx/seadGraphics.h>
#include <heap/seadFrameHeap.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <new>
#include <nn/font/font_ScalableFont.h>
#include <nn/font/font_Util.h>
#include <nn/ui2d/ui2d_Group.h>
#include <nn/ui2d/ui2d_Layout.h>
#include <nn/ui2d/ui2d_Material.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include <nn/ui2d/ui2d_ResExtUserDataList.h>
#include <prim/seadSafeString.h>
#include <utility/aglMultiFilter.h>
#include <utility/aglResParameter.h>

#include "KingSystem/System/UI/ArcResourceMgrEui.h"
#include "KingSystem/System/UI/euiAlignPane.h"
#include "KingSystem/System/UI/euiBoundingEx.h"
#include "KingSystem/System/UI/euiBoxCursorNode.h"
#include "KingSystem/System/UI/euiCapturePane.h"
#include "KingSystem/System/UI/euiDynamicCapturePane.h"
#include "KingSystem/System/UI/euiDynamicCaptureUsePictureEx.h"
#include "KingSystem/System/UI/euiDynamicCaptureUseWindowEx.h"
#include "KingSystem/System/UI/euiFontMgr.h"
#include "KingSystem/System/UI/euiFrameHeapMembers.h"
#include "KingSystem/System/UI/euiMassDrawPane.h"
#include "KingSystem/System/UI/euiMultiArcResourceAccessor.h"
#include "KingSystem/System/UI/euiMultiFilterMaterial.h"
#include "KingSystem/System/UI/euiMultiFilterPictureEx.h"
#include "KingSystem/System/UI/euiMultiFilterWindowEx.h"
#include "KingSystem/System/UI/euiNwAllocator.h"
#include "KingSystem/System/UI/euiPartsEx.h"
#include "KingSystem/System/UI/euiPictureEx.h"
#include "KingSystem/System/UI/euiPictureMaterial.h"
#include "KingSystem/System/UI/euiRootPane.h"
#include "KingSystem/System/UI/euiScalableFontTextBoxEx.h"
#include "KingSystem/System/UI/euiScissorPane.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/euiTagProcessor.h"
#include "KingSystem/System/UI/euiTextBoxEx.h"
#include "KingSystem/System/UI/euiTextSearcher.h"
#include "KingSystem/System/UI/euiWindowEx.h"
#include "KingSystem/System/UI/ui2dBuildArgSet.h"
#include "KingSystem/System/UI/ui2dBuildResSet.h"
#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"
#include "KingSystem/System/UI/ui2dResTextBox.h"

namespace eui {

namespace {

/// Casts the pane to its bounding pane. The original keeps this lookup out of line instead of
/// inlining the runtime type information walk into ClonePaneTree.
[[gnu::noinline]] BoundingEx* castToBoundingEx(nn::ui2d::Pane* pane) {
    return nn::ui2d::DynamicCastMaybe<BoundingEx*>(pane);
}

/// Packs four characters into the little-endian type tag nn::ui2d resources carry.
constexpr u32 makePaneType(char a, char b, char c, char d) {
    return static_cast<u32>(a) | (static_cast<u32>(b) << 8) | (static_cast<u32>(c) << 16) |
           (static_cast<u32>(d) << 24);
}

// The four-character type tags of the nn::ui2d pane resources a layout can be built from.
constexpr u32 kPaneTypePan1 = makePaneType('p', 'a', 'n', '1');
constexpr u32 kPaneTypePic1 = makePaneType('p', 'i', 'c', '1');
constexpr u32 kPaneTypeWnd1 = makePaneType('w', 'n', 'd', '1');
constexpr u32 kPaneTypeTxt1 = makePaneType('t', 'x', 't', '1');
constexpr u32 kPaneTypeBnd1 = makePaneType('b', 'n', 'd', '1');
constexpr u32 kPaneTypePrt1 = makePaneType('p', 'r', 't', '1');

}  // namespace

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

// NON_MATCHING: codegen only. The compiler inlines RegionID::fromText (the original calls an
// out-of-line copy), so the region and language checks are ordered differently, and the register
// allocation and stack slots differ throughout. The same user data is read, the same calls are
// made and the same values are stored.
nn::ui2d::Pane* LayoutEx::BuildPaneObj(nn::ui2d::BuildResultInformation* info,
                                       nn::gfx::Device* device, u32 type, const void* res,
                                       const void* res2, const nn::ui2d::BuildArgSet& args) {
    const nn::ui2d::ResExtUserData* localize_target =
        FindExtUserDataFromList(args.mExtUserDataList, "LocalizeReplaceTarget");

    const nn::ui2d::ResExtUserData* localize_on = nullptr;
    u8 material_count = 0;
    sead::SafeArray<nn::ui2d::ResMaterial*, 9> saved_materials;

    if (localize_target != nullptr) {
        sead::RegionID region;
        sead::RegionLanguageID language;
        if (region.fromText(localize_target->getData())) {
            if (region != sead::EnvUtil::getRegion())
                return nullptr;
        } else if (!sead::EnvUtil::getRegionLanguageFromString(&language,
                                                               localize_target->getData()) ||
                   language != sead::EnvUtil::getRegionLanguage()) {
            return nullptr;
        }

        localize_on = FindExtUserDataFromList(args.mExtUserDataList, "LocalizeReplaceOn");

        nn::ui2d::Pane* parent = args.mParentPane;
        if (parent != nullptr) {
            nn::ui2d::Pane* old = parent->FindPaneByName(localize_on->getData(), true);
            if (old != nullptr) {
                const bool is_picture_or_window = nn::font::IsDerivedFrom<PictureEx>(old) ||
                                                  nn::font::IsDerivedFrom<WindowEx>(old);

                material_count = static_cast<u8>(old->GetMaterialCount());
                for (size_t i = 0; i < material_count; ++i)
                    saved_materials[i] =
                        reinterpret_cast<PictureMaterial*>(old->GetMaterial(i))->mResMaterial;

                old->Finalize(device);
                parent->RemoveChild(old);
                delete old;

                auto* frame_heap = sead::DynamicCast<sead::FrameHeap>(GetNwAllocatorHeap());
                const bool is_viewer = mScreen != nullptr && mScreen->getViewerType() != 0;
                if (frame_heap != nullptr && !is_viewer && !is_picture_or_window) {
                    auto* heap_members = reinterpret_cast<FrameHeapMembers*>(frame_heap);
                    sead::FrameHeap::State state;
                    state.mHeadPtr = heap_members->mHeadPtr;
                    state.mTailPtr = heap_members->mTailPtr;
                    if (heap_members->mDirection == sead::Heap::cHeapDirection_Forward)
                        state.mHeadPtr = old;
                    else
                        state.mTailPtr = old;
                    frame_heap->restoreState(state);
                }
            }
        }
    }

    nn::ui2d::Pane* pane = buildPaneObjImpl_(info, type, res, res2, args);
    if (localize_on != nullptr) {
        pane->SetName(localize_on->getData());
        for (size_t i = 0; i < material_count; ++i)
            reinterpret_cast<PictureMaterial*>(pane->GetMaterial(i))->mResMaterial =
                saved_materials[i];
    }

    afterBuildPane_(pane, args);
    if (mScreen != nullptr)
        mScreen->onPaneBuilt_(pane, this, args);

    return pane;
}

// NON_MATCHING: the compiler schedules the build resource set selection, the font name lookup and
// the font acquisition in a different order and lays the basic blocks out differently; the same
// fields are read, the same font name is resolved and the same runtime type information lookup is
// performed.
bool LayoutEx::isScalableFontTextBox_(const nn::ui2d::ResTextBox* res,
                                      const nn::ui2d::ResTextBox* res2,
                                      const nn::ui2d::BuildArgSet& args) {
    const auto* searcher = static_cast<const eui::TextSearcher*>(args.mTextSearcher);
    if (searcher->getTagProcessor()->getFontMgr()->getScalableFontMgr() == nullptr)
        return false;

    const nn::ui2d::ResTextBox* text_box_res = res;
    const nn::ui2d::BuildResSet* build_res_set = args.mBuildResSet;
    if (res2 != nullptr && (args.mFlags & 1) == 0) {
        text_box_res = res2;
        build_res_set = args.mPartsBuildResSet;
    }

    // Resolve the name of the font the text box resource refers to from the build resource set's
    // font name table.
    const char* name = build_res_set->mFontNames->getName(text_box_res->mFontIndex);

    nn::font::FontBase* font =
        mResourceAccessor->AcquireFont(sead::GraphicsNvn::instance()->getDevice(), name);
    // The original inlines the runtime type information walk; nn::font::IsDerivedFrom is kept out
    // of line, so the inline ui2d cast is used to reproduce it.
    return nn::ui2d::DynamicCastMaybe<nn::font::ScalableFont*>(font) != nullptr;
}

// NON_MATCHING: register allocation only. The compiler materialises the build argument set's
// user-data list into a callee-saved register before the string address and moves it into the
// argument register, so one extra move precedes each FindExtUserDataFromList call; the branches,
// the allocations, the constructor calls and the stored values are identical.
nn::ui2d::Pane* LayoutEx::buildPaneObjImpl_(nn::ui2d::BuildResultInformation* info, u32 type,
                                            const void* res, const void* res2,
                                            const nn::ui2d::BuildArgSet& args) {
    nn::ui2d::Pane* pane = nullptr;

    switch (type) {
    case kPaneTypePan1:
        if (FindExtUserDataFromList(args.mExtUserDataList, "CaptureOn") != nullptr) {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0x2f0, 0x10);
            if (memory != nullptr)
                pane = new (memory) CapturePane(static_cast<const nn::ui2d::ResPane*>(res), args);
        } else if (FindExtUserDataFromList(args.mExtUserDataList, "DynamicCaptureOn") != nullptr) {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0x310, 0x10);
            if (memory != nullptr)
                pane = new (memory)
                    DynamicCapturePane(static_cast<const nn::ui2d::ResPane*>(res), args);
        } else if (FindExtUserDataFromList(args.mExtUserDataList, "ScissorOn") != nullptr) {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0xe0, 0x10);
            if (memory != nullptr)
                pane = new (memory) ScissorPane(static_cast<const nn::ui2d::ResPane*>(res), args);
        } else if (FindExtUserDataFromList(args.mExtUserDataList, "AlignOn") != nullptr) {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0xf0, 0x10);
            if (memory != nullptr)
                pane = new (memory) AlignPane(static_cast<const nn::ui2d::ResPane*>(res), args);
        } else if (args.mParentPane != nullptr) {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0xe0, 0x10);
            if (memory != nullptr)
                pane =
                    new (memory) nn::ui2d::Pane(static_cast<const nn::ui2d::ResPane*>(res), args);
        } else {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0xf0, 0x10);
            if (memory != nullptr)
                pane = new (memory) RootPane(static_cast<const nn::ui2d::ResPane*>(res), args);
        }
        break;
    case kPaneTypePic1:
        if (FindExtUserDataFromList(args.mExtUserDataList, "FrameBufferUse") != nullptr) {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0x130, 0x10);
            if (memory != nullptr)
                pane = new (memory)
                    MultiFilterPictureEx(static_cast<const nn::ui2d::ResPicture*>(res),
                                         static_cast<const nn::ui2d::ResPicture*>(res2), args);
        } else if (FindExtUserDataFromList(args.mExtUserDataList, "DynamicCaptureUseName") !=
                   nullptr) {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0x120, 0x10);
            if (memory != nullptr)
                pane = new (memory) DynamicCaptureUsePictureEx(
                    static_cast<const nn::ui2d::ResPicture*>(res),
                    static_cast<const nn::ui2d::ResPicture*>(res2), args);
        } else if (FindExtUserDataFromList(args.mExtUserDataList, "MassDrawOn") != nullptr) {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0x270, 0x10);
            if (memory != nullptr)
                pane =
                    new (memory) MassDrawPane(static_cast<const nn::ui2d::ResPicture*>(res),
                                              static_cast<const nn::ui2d::ResPicture*>(res2), args);
        } else {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0x110, 0x10);
            if (memory != nullptr)
                pane = new (memory) PictureEx(static_cast<const nn::ui2d::ResPicture*>(res),
                                              static_cast<const nn::ui2d::ResPicture*>(res2), args);
        }
        break;
    case kPaneTypeWnd1:
        if (FindExtUserDataFromList(args.mExtUserDataList, "FrameBufferUse") != nullptr) {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0x160, 0x10);
            if (memory != nullptr)
                pane = new (memory)
                    MultiFilterWindowEx(static_cast<const nn::ui2d::ResWindow*>(res),
                                        static_cast<const nn::ui2d::ResWindow*>(res2), args);
        } else if (FindExtUserDataFromList(args.mExtUserDataList, "DynamicCaptureUseName") !=
                   nullptr) {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0x150, 0x10);
            if (memory != nullptr)
                pane = new (memory)
                    DynamicCaptureUseWindowEx(static_cast<const nn::ui2d::ResWindow*>(res),
                                              static_cast<const nn::ui2d::ResWindow*>(res2), args);
        } else {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0x140, 0x10);
            if (memory != nullptr)
                pane = new (memory) WindowEx(static_cast<const nn::ui2d::ResWindow*>(res),
                                             static_cast<const nn::ui2d::ResWindow*>(res2), args);
        }
        break;
    case kPaneTypeBnd1: {
        auto* memory = nn::ui2d::Layout::AllocateMemory(0xe0, 0x10);
        if (memory != nullptr)
            pane = new (memory) BoundingEx(static_cast<const nn::ui2d::ResBounding*>(res),
                                           static_cast<const nn::ui2d::ResBounding*>(res2), args);
        break;
    }
    case kPaneTypePrt1: {
        auto* memory = nn::ui2d::Layout::AllocateMemory(0x100, 0x10);
        if (memory != nullptr)
            pane = new (memory) PartsEx(static_cast<const nn::ui2d::ResParts*>(res),
                                        static_cast<const nn::ui2d::ResParts*>(res2), args);
        break;
    }
    case kPaneTypeTxt1: {
        const auto* text_box_res = static_cast<const nn::ui2d::ResTextBox*>(res);
        const auto* text_box_res2 = static_cast<const nn::ui2d::ResTextBox*>(res2);
        nn::ui2d::TextBox::InitializeStringParam param;
        nn::ui2d::TextBox* text_box = nullptr;
        if (isScalableFontTextBox_(text_box_res, text_box_res2, args)) {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0x170, 0x10);
            if (memory != nullptr)
                text_box =
                    new (memory) ScalableFontTextBoxEx(text_box_res, text_box_res2, args, &param);
        } else {
            auto* memory = nn::ui2d::Layout::AllocateMemory(0x160, 0x10);
            if (memory != nullptr)
                text_box = new (memory) TextBoxEx(text_box_res, text_box_res2, args, &param);
        }
        if (mScreen != nullptr)
            mScreen->adjustScalableFontTextBoxSize_(text_box, this, args);
        text_box->InitializeString(info, sead::GraphicsNvn::instance()->getDevice(), args, param);
        pane = text_box;
        break;
    }
    default:
        break;
    }

    return pane;
}

LayoutEx* LayoutEx::BuildPartsLayout(nn::ui2d::BuildResultInformation* info,
                                     nn::gfx::Device* device, const char* name,
                                     const nn::ui2d::Layout::PartsBuildDataSet& data_set,
                                     const nn::ui2d::BuildArgSet& args) {
    auto* layout = static_cast<LayoutEx*>(args.mLayout);
    if (layout->mScreen != nullptr)
        name = layout->mScreen->replacePartsLayoutName(
            name, static_cast<PartsEx*>(data_set.mPartsPane), layout);

    attachPartsLayoutArchive_(sead::SafeStringBase<char>(name));

    const void* res = GetLayoutResourceData(name);
    LayoutEx* parts_layout = doCreatePartsLayout_(name, data_set, args);
    parts_layout->mParentLayout = this;
    parts_layout->BuildImpl(info, device, res, mResourceAccessor, args, &data_set);
    return parts_layout;
}

// NON_MATCHING: the modelled ArcResourceMgr::findArcResource carries an extra defaulted parameter,
// so the compiler sets that argument before the call; the call and its result are identical.
bool LayoutEx::attachPartsLayoutArchive_(const sead::SafeStringBase<char>& name) {
    auto* multi_accessor = nn::ui2d::DynamicCastMaybe<MultiArcResourceAccessor*>(mResourceAccessor);
    if (multi_accessor == nullptr)
        return true;

    const auto* archive = multi_accessor->mArcResourceMgr->findArcResource(name);
    if (archive == nullptr)
        return false;

    if (multi_accessor->isArchiveAttached(archive->mData))
        return true;

    multi_accessor->attachArchive(archive->mData,
                                  reinterpret_cast<nn::gfx::ResTextureFile*>(archive->mFile));
    return true;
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

[[gnu::noinline]] const nn::ui2d::ResExtUserData*
FindExtUserDataFromList(const nn::ui2d::ResExtUserDataList* list, const char* name) {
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
    if (auto* capture_pane = nn::ui2d::DynamicCastMaybe<CapturePane*>(pane))
        capture_pane->RequestCapture();

    for (nn::ui2d::Pane& child : pane->GetChildList())
        IteratePaneForRequestCapture(&child);
}

void IteratePaneForSetupPaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout) {
    if (auto* parts = nn::ui2d::DynamicCastMaybe<PartsEx*>(pane))
        layout = parts->mLayout;

    SetupCapturePaneAfterBuild(pane, layout);

    for (nn::ui2d::Pane& child : pane->GetChildList())
        IteratePaneForSetupPaneAfterBuild(&child, layout);
}

void SetupPaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout) {
    AdjustPaneSizeToTextSize(pane, layout);
    CenteringPanePair(pane);
    ApplyDynamicCaptureUse(pane, layout);
}

// NON_MATCHING: codegen only. The base-position adjustment is compiled into branchless conditional
// assignments instead of the original's branches, and the floating-point arithmetic is scheduled
// in a different order.
void CalcPaneBoundBox(sead::BoundBox2<f32>* box, const nn::ui2d::Pane& pane) {
    const nn::util::MatrixT4x3fType& mtx = pane.GetMtx();
    const nn::ui2d::Size& size = pane.GetSize();

    const f32 half_width = sead::Mathf::abs(size.width * mtx.m[0][0]) * 0.5f;
    const f32 half_height = sead::Mathf::abs(size.height * mtx.m[1][1]) * 0.5f;

    f32 x = mtx.m[0][3];
    if ((pane.mBasePosition & 0x3) == 2)
        x -= half_width;
    else if ((pane.mBasePosition & 0x3) == 1)
        x += half_width;

    f32 y = mtx.m[1][3];
    if (((pane.mBasePosition >> 2) & 0x3) == 2)
        y += half_height;
    else if (((pane.mBasePosition >> 2) & 0x3) == 1)
        y -= half_height;

    box->set(sead::Vector2f(x - half_width, y - half_height),
             sead::Vector2f(x + half_width, y + half_height));
}

// NON_MATCHING: codegen only. The floating-point arithmetic and the member loads are scheduled in a
// different order and use different registers; the computed values are identical.
void AdjustPaneSizeToTextSize(nn::ui2d::Pane* pane, LayoutEx* layout) {
    const nn::ui2d::ResExtUserData* on_data = pane->FindExtUserDataByName("AdjustToTextOn");
    if (on_data == nullptr)
        return;

    auto* text_box = nn::ui2d::DynamicCastMaybe<TextBoxEx*>(
        layout->GetPane()->FindPaneByName(on_data->getData(), true));
    if (text_box == nullptr)
        return;

    f32 margin_width = 0.0f;
    f32 margin_height = 0.0f;
    bool width_margin_only = false;
    const nn::ui2d::ResExtUserData* margin_data = pane->FindExtUserDataByName("AdjustToTextMargin");
    if (margin_data != nullptr) {
        const f32* margin = reinterpret_cast<const f32*>(margin_data->getData());
        margin_width = margin[0];
        if (margin_data->dataLength >= 2)
            margin_height = margin[1];
        else
            width_margin_only = true;
    }

    f32 frame_width = 0.0f;
    f32 frame_height = 0.0f;
    if (nn::ui2d::DynamicCastMaybe<WindowEx*>(pane) != nullptr) {
        auto* window = static_cast<WindowEx*>(pane);
        frame_width = window->mFrameLeft + window->mFrameRight;
        if (window->mFrameType == 2)
            frame_width = window->mFrameRight * 2.0f;
        frame_height = window->mFrameTop + window->mFrameBottom;
    }

    const nn::ui2d::ResExtUserData* min_size_data =
        pane->FindExtUserDataByName("AdjustToTextMinSize");
    if (min_size_data != nullptr && min_size_data->dataLength != 0) {
        const f32* min_size = reinterpret_cast<const f32*>(min_size_data->getData());
        frame_width = sead::Mathf::max(frame_width, min_size[0]);
        if (min_size_data->dataLength != 1)
            frame_height = sead::Mathf::max(frame_height, min_size[1]);
    }

    const nn::ui2d::Rect rect = text_box->GetTextDrawRect();
    const f32 width = sead::Mathf::max(margin_width * 2.0f + (rect.right - rect.left), frame_width);

    f32 height;
    if (width_margin_only) {
        height = pane->GetSize().height;
    } else {
        height = sead::Mathf::max(margin_height * 2.0f + (rect.bottom - rect.top), frame_height);
    }

    pane->SetSize(nn::ui2d::Size{width, height});
    layout->mFlags |= LayoutEx::Flag_PaneSizeAdjusted;
}

// NON_MATCHING: register allocation only. The same operations are emitted in the same order, but
// the compiler assigns the pane pointers to different registers.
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

    TextBoxEx* aligned;
    nn::ui2d::Pane* other;
    f32 sign;
    if (auto* right_box = nn::ui2d::DynamicCastMaybe<TextBoxEx*>(right)) {
        if ((right_box->mTextAlignment & 0x3) != 1)
            return;
        aligned = right_box;
        other = left;
        sign = 1.0f;
    } else if (auto* left_box = nn::ui2d::DynamicCastMaybe<TextBoxEx*>(left)) {
        if ((left_box->mTextAlignment & 0x3) != 2)
            return;
        aligned = left_box;
        other = right;
        sign = -1.0f;
    } else {
        return;
    }

    const nn::ui2d::ResExtUserData* margin_data =
        pane->FindExtUserDataByName("CenteringPairMargin");
    const f32 margin =
        margin_data != nullptr ? *reinterpret_cast<const f32*>(margin_data->getData()) : 0.0f;

    const nn::ui2d::Rect rect = aligned->GetTextDrawRect();
    const f32 text_width = rect.right - rect.left;
    const f32 other_width = other->GetSize().width;
    const f32 total = margin + other_width + text_width;

    other->mPosition.x = sign * (other_width - total) * 0.5f;
    other->mFlags |= 1 << nn::ui2d::PaneFlag_IsGlobalMatrixDirty;

    aligned->mPosition.x = sign * ((total + aligned->GetSize().width) * 0.5f - text_width);
    aligned->mFlags |= 1 << nn::ui2d::PaneFlag_IsGlobalMatrixDirty;
}

// NON_MATCHING: codegen only. The sead string temporaries and the token search are built in a
// different order and use different registers; the same path is resolved.
nn::ui2d::Pane* FindPaneByPath(const char* path, LayoutEx* layout, LayoutEx** out_layout) {
    if (*path == '/') {
        while (layout->mParentLayout != nullptr)
            layout = layout->mParentLayout;
        ++path;
    }
    if (*path == '\0')
        return nullptr;

    const sead::SafeStringBase<char> path_str(path);
    const sead::SafeStringBase<char> delimiter("/");
    const sead::SafeStringBase<char> parent_name("..");
    sead::FixedSafeString<64> name;

    s32 start = 0;
    while (true) {
        const s32 length = path_str.calcLength();
        if (start <= length) {
            name.clear();
            char* buffer = name.getBuffer();
            const s32 capacity = name.getBufferSize();
            const sead::SafeStringBase<char> rest = path_str.getPart(start);
            const s32 end = rest.findIndex(delimiter);
            const s32 token_length = end < 0 ? rest.calcLength() : end;
            s32 n = 0;
            while (n < capacity && n < token_length) {
                buffer[n] = rest.cstr()[n];
                ++n;
            }
            buffer[n] = '\0';
            start += token_length + 1;
        }

        if (start == length + 1) {
            if (out_layout != nullptr)
                *out_layout = layout;
            return layout->GetPane()->FindPaneByName(name.cstr(), true);
        }

        if (name == parent_name) {
            layout = layout->mParentLayout;
            if (layout == nullptr)
                return nullptr;
        } else {
            layout = layout->findPartsLayout(name.cstr());
            if (layout == nullptr)
                return nullptr;
        }
    }
}

void ApplyCaptureUse(nn::ui2d::Pane* pane, LayoutEx* layout) {
    if (nn::ui2d::DynamicCastMaybe<PictureEx*>(pane) == nullptr &&
        nn::ui2d::DynamicCastMaybe<WindowEx*>(pane) == nullptr)
        return;

    const nn::ui2d::ResExtUserData* name_data = pane->FindExtUserDataByName("CaptureUseName");
    if (name_data == nullptr)
        return;
    const nn::ui2d::ResExtUserData* index_data = pane->FindExtUserDataByName("CaptureUseIndex");
    if (index_data == nullptr)
        return;

    auto* capture = nn::ui2d::DynamicCastMaybe<CapturePane*>(
        FindPaneByPath(name_data->getData(), layout, nullptr));
    if (capture == nullptr)
        return;

    const s32 material_index = *reinterpret_cast<const s32*>(index_data->getData());
    const u8 material_count = static_cast<u8>(pane->GetMaterialCount());
    for (u32 i = 0; i < material_count; ++i) {
        auto* material = reinterpret_cast<MultiFilterMaterial*>(pane->GetMaterial(i));
        if (static_cast<s32>(material->mTexMapCounts & 0x3) > material_index)
            material->mTexMap[material_index].mTexture = &capture->mTextureInfo;
    }
}

// NON_MATCHING: codegen only. The compiler merges the setup of the two tail calls into one path, so
// the argument registers are prepared earlier and the frame is arranged differently.
void ApplyDynamicCaptureUse(nn::ui2d::Pane* pane, LayoutEx* layout) {
    auto* picture = nn::ui2d::DynamicCastMaybe<DynamicCaptureUsePictureEx*>(pane);
    auto* window = nn::ui2d::DynamicCastMaybe<DynamicCaptureUseWindowEx*>(pane);
    if (picture == nullptr && window == nullptr)
        return;

    const nn::ui2d::ResExtUserData* name_data =
        pane->FindExtUserDataByName("DynamicCaptureUseName");
    if (name_data == nullptr)
        return;
    const nn::ui2d::ResExtUserData* index_data =
        pane->FindExtUserDataByName("DynamicCaptureUseIndex");
    if (index_data == nullptr)
        return;

    auto* capture = nn::ui2d::DynamicCastMaybe<DynamicCapturePane*>(
        FindPaneByPath(name_data->getData(), layout, nullptr));
    if (capture == nullptr)
        return;

    const u8 material_index = static_cast<u8>(*reinterpret_cast<const u32*>(index_data->getData()));
    if (picture != nullptr)
        picture->setupDynamicCapture(capture, material_index);
    else
        window->setupDynamicCapture(capture, material_index);
}

// NON_MATCHING: register allocation only. The operations and their order match; the compiler
// assigns the pane pointers to different registers.
agl::utl::MultiFilter* InitializeMultiFilter(sead::Heap* heap, const nn::ui2d::Pane& pane,
                                             LayoutEx* layout) {
    const nn::ui2d::ResExtUserData* data = pane.FindExtUserDataByName("MultiFilterFile");
    Screen* screen = layout->mScreen;

    if (data == nullptr) {
        if (screen == nullptr || screen->getViewerType() == 0)
            return nullptr;
    } else if (screen != nullptr && screen->getViewerType() == 0) {
        for (auto& entry : screen->mMultiFilterList) {
            if (entry.mName == data->getData())
                return entry.mMultiFilter;
        }
    }

    auto* filter = new (heap) agl::utl::MultiFilter();
    filter->initialize(heap, heap);
    filter->mIsInitialized = true;

    if (data != nullptr && screen != nullptr) {
        sead::FormatFixedSafeString<256> name("%s.baglmf", data->getData());
        const void* param = screen->mScreenMgr->getMultiFilterParameterData(name);
        if (param != nullptr) {
            agl::utl::ResParameterArchive archive(param);
            filter->applyResParameterArchive(archive);
        }
    }

    if (data != nullptr && screen != nullptr) {
        auto* entry = new (heap) ScreenMultiFilterEntry();
        entry->mMultiFilter = filter;
        entry->mName = data->getData();
        screen->mMultiFilterList.pushFront(entry);
    }

    return filter;
}

void SetTextureInfoFromTexMap(nn::ui2d::TextureInfo* info, const nn::ui2d::TexMap& tex_map) {
    const nn::ui2d::TextureInfo* texture = tex_map.mTexture;

    // Reset to the "no texture" sentinel before binding the texture the map refers to.
    info->mTexture = reinterpret_cast<nn::ui2d::ResourceTextureInfo*>(-1);
    info->mTexture = texture->mTexture;
}

// The allocation sizes are the sizes of the original eui pane types; the class models are not
// widened to match them, so the literals are used instead of sizeof.
nn::ui2d::Pane* ClonePaneTree(const nn::ui2d::Pane* pane, LayoutEx* layout, bool arg) {
    nn::ui2d::Pane* src = const_cast<nn::ui2d::Pane*>(pane);
    nn::ui2d::Pane* clone;

    if (auto* capture = nn::ui2d::DynamicCastMaybe<CapturePane*>(src)) {
        auto* capture_clone =
            static_cast<CapturePane*>(nn::ui2d::Layout::AllocateMemory(0x2f0, 0x10));
        if (capture_clone != nullptr)
            new (capture_clone) CapturePane(*capture, layout);
        clone = capture_clone;
    } else if (auto* dynamic_capture = nn::ui2d::DynamicCastMaybe<DynamicCapturePane*>(src)) {
        auto* dynamic_capture_clone =
            static_cast<DynamicCapturePane*>(nn::ui2d::Layout::AllocateMemory(0x310, 0x10));
        if (dynamic_capture_clone != nullptr)
            new (dynamic_capture_clone) DynamicCapturePane(*dynamic_capture, layout);
        clone = dynamic_capture_clone;
    } else if (auto* scissor = nn::ui2d::DynamicCastMaybe<ScissorPane*>(src)) {
        auto* scissor_clone =
            static_cast<ScissorPane*>(nn::ui2d::Layout::AllocateMemory(0xe0, 0x10));
        if (scissor_clone != nullptr)
            new (scissor_clone) ScissorPane(*scissor);
        clone = scissor_clone;
    } else if (auto* mass_draw = nn::ui2d::DynamicCastMaybe<MassDrawPane*>(src)) {
        auto* mass_draw_clone =
            static_cast<MassDrawPane*>(nn::ui2d::Layout::AllocateMemory(0x270, 0x10));
        if (mass_draw_clone != nullptr)
            new (mass_draw_clone) MassDrawPane(*mass_draw);
        clone = mass_draw_clone;
    } else if (auto* multi_filter_picture =
                   nn::ui2d::DynamicCastMaybe<MultiFilterPictureEx*>(src)) {
        auto* multi_filter_picture_clone =
            static_cast<MultiFilterPictureEx*>(nn::ui2d::Layout::AllocateMemory(0x130, 0x10));
        if (multi_filter_picture_clone != nullptr)
            new (multi_filter_picture_clone) MultiFilterPictureEx(*multi_filter_picture, layout);
        clone = multi_filter_picture_clone;
    } else if (auto* multi_filter_window = nn::ui2d::DynamicCastMaybe<MultiFilterWindowEx*>(src)) {
        auto* multi_filter_window_clone =
            static_cast<MultiFilterWindowEx*>(nn::ui2d::Layout::AllocateMemory(0x160, 0x10));
        if (multi_filter_window_clone != nullptr)
            new (multi_filter_window_clone) MultiFilterWindowEx(*multi_filter_window, layout);
        clone = multi_filter_window_clone;
    } else if (auto* capture_use_picture =
                   nn::ui2d::DynamicCastMaybe<DynamicCaptureUsePictureEx*>(src)) {
        auto* capture_use_picture_clone =
            static_cast<DynamicCaptureUsePictureEx*>(nn::ui2d::Layout::AllocateMemory(0x120, 0x10));
        if (capture_use_picture_clone != nullptr)
            new (capture_use_picture_clone) DynamicCaptureUsePictureEx(*capture_use_picture);
        clone = capture_use_picture_clone;
    } else if (auto* capture_use_window =
                   nn::ui2d::DynamicCastMaybe<DynamicCaptureUseWindowEx*>(src)) {
        auto* capture_use_window_clone =
            static_cast<DynamicCaptureUseWindowEx*>(nn::ui2d::Layout::AllocateMemory(0x150, 0x10));
        if (capture_use_window_clone != nullptr)
            new (capture_use_window_clone) DynamicCaptureUseWindowEx(*capture_use_window);
        clone = capture_use_window_clone;
    } else if (auto* scalable_font = nn::ui2d::DynamicCastMaybe<ScalableFontTextBoxEx*>(src)) {
        auto* scalable_font_clone =
            static_cast<ScalableFontTextBoxEx*>(nn::ui2d::Layout::AllocateMemory(0x170, 0x10));
        if (scalable_font_clone != nullptr)
            new (scalable_font_clone) ScalableFontTextBoxEx(*scalable_font, layout);
        clone = scalable_font_clone;
    } else if (auto* picture = nn::ui2d::DynamicCastMaybe<PictureEx*>(src)) {
        auto* picture_clone =
            static_cast<PictureEx*>(nn::ui2d::Layout::AllocateMemory(0x110, 0x10));
        if (picture_clone != nullptr)
            new (picture_clone) PictureEx(*picture);
        clone = picture_clone;
    } else if (auto* window = nn::ui2d::DynamicCastMaybe<WindowEx*>(src)) {
        auto* window_clone = static_cast<WindowEx*>(nn::ui2d::Layout::AllocateMemory(0x140, 0x10));
        if (window_clone != nullptr)
            new (window_clone) WindowEx(*window);
        clone = window_clone;
    } else if (auto* text_box = nn::ui2d::DynamicCastMaybe<TextBoxEx*>(src)) {
        auto* text_box_clone =
            static_cast<TextBoxEx*>(nn::ui2d::Layout::AllocateMemory(0x160, 0x10));
        if (text_box_clone != nullptr)
            new (text_box_clone) TextBoxEx(*text_box, layout);
        clone = text_box_clone;
    } else if (auto* bounding = castToBoundingEx(src)) {
        auto* bounding_clone =
            static_cast<BoundingEx*>(nn::ui2d::Layout::AllocateMemory(0xe0, 0x10));
        if (bounding_clone != nullptr)
            new (bounding_clone) BoundingEx(*bounding);
        clone = bounding_clone;
    } else if (auto* parts = nn::ui2d::DynamicCastMaybe<PartsEx*>(src)) {
        if (arg) {
            auto* parts_clone =
                static_cast<PartsEx*>(nn::ui2d::Layout::AllocateMemory(0x100, 0x10));
            if (parts_clone != nullptr)
                new (parts_clone) PartsEx(*parts);
            parts_clone->mLayout = layout;
            layout->SetPane(parts_clone);
            clone = parts_clone;
        } else {
            LayoutEx* source_layout = parts->mLayout;
            auto* parts_layout = new (nn::ui2d::Layout::AllocateMemory(0x98, 0x10))
                LayoutEx(*source_layout, parts->GetName(), layout);
            auto* parts_clone = nn::ui2d::DynamicCastMaybe<PartsEx*>(parts_layout->GetPane());
            parts_clone->mLayout = parts_layout;
            return parts_layout->GetPane();
        }
    } else if (auto* align = nn::ui2d::DynamicCastMaybe<AlignPane*>(src)) {
        auto* align_clone = static_cast<AlignPane*>(nn::ui2d::Layout::AllocateMemory(0xf0, 0x10));
        if (align_clone != nullptr)
            new (align_clone) AlignPane(*align, layout);
        clone = align_clone;
    } else if (auto* root = nn::ui2d::DynamicCastMaybe<RootPane*>(src)) {
        auto* root_clone = static_cast<RootPane*>(nn::ui2d::Layout::AllocateMemory(0xf0, 0x10));
        if (root_clone != nullptr)
            new (root_clone) RootPane(*root, layout);
        clone = root_clone;
    } else {
        auto* pane_clone =
            static_cast<nn::ui2d::Pane*>(nn::ui2d::Layout::AllocateMemory(0xe0, 0x10));
        if (pane_clone != nullptr)
            new (pane_clone) nn::ui2d::Pane(*src);
        clone = pane_clone;
    }

    for (nn::ui2d::Pane& child : src->GetChildList())
        clone->AppendChild(ClonePaneTree(&child, layout, false));

    return clone;
}

nn::ui2d::Group* CloneGroup(const nn::ui2d::Group& group, nn::ui2d::Pane* pane) {
    const char* name = group.GetName();
    auto* clone =
        static_cast<nn::ui2d::Group*>(nn::ui2d::Layout::AllocateMemory(sizeof(nn::ui2d::Group), 4));
    if (clone != nullptr)
        new (clone) nn::ui2d::Group(name);

    // The list is only read; the const iterator helpers are emitted out of line, so the loop uses
    // the non-const iterator like the pane child walks do.
    for (auto& node : const_cast<nn::ui2d::Group&>(group).mPaneList)
        clone->AppendPane(pane->FindPaneByName(node.mPane->GetName(), true));

    return clone;
}

}  // namespace eui
