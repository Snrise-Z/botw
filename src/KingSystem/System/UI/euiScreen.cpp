#include "KingSystem/System/UI/euiScreen.h"

#include <basis/seadNew.h>
#include <common/aglDrawContext.h>
#include <controller/seadControllerMgr.h>
#include <gfx/nin/seadGraphicsNvn.h>
#include <gfx/seadDrawContext.h>
#include <heap/seadHeap.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <prim/seadSafeString.h>

#include "Game/UI/uiScreenFactory.h"
#include "KingSystem/System/UI/ArcResource.h"
#include "KingSystem/System/UI/ArcResourceMgr.h"
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiButtonBase.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiCheckButton.h"
#include "KingSystem/System/UI/euiCheckKeepButton.h"
#include "KingSystem/System/UI/euiConstantBuffer.h"
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/System/UI/euiControlCreator.h"
#include "KingSystem/System/UI/euiDrawInfoEx.h"
#include "KingSystem/System/UI/euiEffectUser.h"
#include "KingSystem/System/UI/euiHoverButton.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageMgr.h"
#include "KingSystem/System/UI/euiMultiArcResourceAccessor.h"
#include "KingSystem/System/UI/euiPartsEx.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/euiSoundUser.h"
#include "KingSystem/System/UI/euiTagProcessor.h"
#include "KingSystem/System/UI/euiTapButton.h"
#include "KingSystem/System/UI/euiTextBoxEx.h"
#include "KingSystem/System/UI/euiUIController.h"
#include "KingSystem/System/UI/euiUniteButton.h"
#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"
#include "KingSystem/System/UI/ui2dPaneView.h"

namespace eui {

namespace {

/// Compares a name against a name stored in a pane, up to the fixed maximum length of a pane name.
bool isNameEqual(const char* name, const char* pane_name) {
    for (s32 i = 0; i < 64; ++i) {
        if (name[i] != pane_name[i])
            return false;
        if (name[i] == '\0')
            return true;
    }
    return true;
}

}  // namespace

// NON_MATCHING: clang does not inline the DynamicCastMaybe<CheckKeepButton*, AnimButton> cast (its
// inline cost is just above the threshold, so it calls the out-of-line copy) and turns the
// checked/unchecked event name into a conditional select; the casts, the events and their order
// are the same.
void Screen::buttonStateChangeCallback(AnimButton* button, ButtonBase::State state,
                                       ButtonBase::State next_state) {
    switch (state) {
    case ButtonBase::State::OnStart:
        doButtonOnEnd_(button);
        break;
    case ButtonBase::State::OffStart:
        doButtonOffEnd_(button);
        break;
    case ButtonBase::State::DownStart:
        doButtonDownEnd_(button);
        break;
    case ButtonBase::State::Cancel:
        doButtonCancelEnd_(button);
        break;
    default:
        break;
    }

    if (next_state == ButtonBase::State::OnStart) {
        doButtonOnStart_(button);
        if (mSoundLink2User == nullptr)
            return;
        if (!mButtonStateChanged) {
            mButtonStateChanged = 1;
            return;
        }
        if (!button->IsDowning())
            invokeSoundLink2ButtonEvent_(button, "_on");
        return;
    }

    if (next_state == ButtonBase::State::OffStart) {
        doButtonOffStart_(button);
        return;
    }

    if (next_state == ButtonBase::State::Cancel) {
        doButtonCancelStart_(button);
        return;
    }

    if (next_state != ButtonBase::State::DownStart)
        return;

    doButtonDownStart_(button);
    if (mSoundLink2User == nullptr)
        return;

    mSoundLink2User->setSoundProperty(button->mSoundProperty);

    if (button->IsPlayDisableAnim()) {
        invokeSoundLink2ButtonEvent_(button, "_noeffect");
        return;
    }

    bool played = false;
    if (nn::ui2d::DynamicCastMaybe<CheckKeepButton*, AnimButton>(button) != nullptr) {
        invokeSoundLink2ButtonEvent_(button, "_check");
        played = true;
    } else if (auto* check_button = nn::ui2d::DynamicCastMaybe<CheckButton*, AnimButton>(button)) {
        if (check_button->mCheckEnabled) {
            invokeSoundLink2ButtonEvent_(button, check_button->mChecked ? "_check" : "_uncheck");
            played = true;
        }
    }

    if (auto* unite_button = nn::ui2d::DynamicCastMaybe<UniteButton*, AnimButton>(button)) {
        if (unite_button->mButtonType == 0) {
            invokeSoundLink2ButtonEvent_(button, unite_button->mChecked ? "_check" : "_uncheck");
            return;
        }
        if (unite_button->mButtonType == 1 && !unite_button->mChecked) {
            invokeSoundLink2ButtonEvent_(button, "_check");
            return;
        }
    }

    if (!played)
        invokeSoundLink2ButtonEvent_(button, "_decide");
}

void Screen::updateControl_() {
    const f32 step = getAnimationStep_();

    for (ControlBase& control : mControlList)
        control.Update(step);
}

void Screen::updateAnimator_() {
    const f32 step = getAnimationStep_();

    for (auto it = mActiveAnimators.begin(); it != mActiveAnimators.end();) {
        Animator& animator = *it;
        ++it;

        animator.Animate();

        if (animator.mRate != 0.0f && animator.mEnabled) {
            animator.UpdateFrame(step);
            continue;
        }

        if (animator.mFlags & Animator::Flag_FinishedProcessed) {
            mActiveAnimators.erase(mActiveAnimators.iterator_to(animator));
            animator.mFlags &= Animator::Flag_StateMask;
            continue;
        }

        animator.AnimTransform::SetEnabled(false);
        animator.mRate = 0.0f;
        animator.mLayout->animatorDisableCallback(&animator);

        const u8 flags = animator.mFlags;
        animator.mFlags = flags & Animator::Flag_StateMask;
        if (flags & Animator::Flag_Finished)
            animator.mFlags |= Animator::Flag_FinishedProcessed;
        else
            mActiveAnimators.erase(mActiveAnimators.iterator_to(animator));
    }
}

// NON_MATCHING: clang loads mUIController once in the shared registerWith tail instead of once in
// each branch; the controller selection and the registerWith call are identical.
void Screen::registerController_() {
    sead::ControllerMgr* mgr = sead::ControllerMgr::instance();

    if (!isEnableControl())
        return;

    if (mIsButtonUpdateEnabled) {
        if (mgr->getControllerNum() < 2)
            return;
        sead::Controller* controller = mgr->getController(1);
        if (controller == nullptr)
            return;
        mUIController->registerWith(controller, true);
        return;
    }

    sead::Controller* controller = nullptr;
    if (sead::ControllerMgr::instance()->getControllerNum() != 0)
        controller = sead::ControllerMgr::instance()->getController(0);
    mUIController->registerWith(controller, true);
}

void Screen::unregisterController_() {
    if (!isEnableControl())
        return;

    mUIController->unregister();
    mUIController->setIdle();
}

void Screen::setupPaneAfterBuild_(nn::ui2d::Pane* pane, LayoutEx* layout, u32* arg) {
    SetupPaneAfterBuild(pane, layout);
    HoverButton::CreateHoverButton(pane, layout, mButtonGroup);
    TapButton::CreateTapButton(pane, layout, mButtonGroup);

    if (auto* text_box = nn::ui2d::DynamicCast<TextBoxEx*, nn::ui2d::Pane>(pane))
        text_box->createLetterAnimControl_(&mControlList, layout);

    countEffectLinkPane_(pane, arg);
}

void Screen::iteratePaneForAdjustPaneSizeToTextSize_(nn::ui2d::Pane* pane, LayoutEx* layout) {
    if (auto* parts = nn::ui2d::DynamicCast<PartsEx*, nn::ui2d::Pane>(pane))
        layout = parts->mLayout;

    AdjustPaneSizeToTextSize(pane, layout);

    auto* view = reinterpret_cast<nn::ui2d::PaneView*>(pane);
    for (nn::ui2d::Pane& child : view->mChildList)
        iteratePaneForAdjustPaneSizeToTextSize_(&child, layout);
}

void Screen::setPropertyDefinitionCallbackStatic_(void* ctx, xlink2::UserInstanceSLink* instance) {
    static_cast<Screen*>(ctx)->setSlink2PropertyDefinition_(instance);
}

void Screen::openStart_(OpenOption option) {
    if (mFlags & Flag_CaptureEnabled)
        IteratePaneForSetupPaneAfterBuild(mLayout->GetPane(), mLayout);

    switch (option) {
    case static_cast<OpenOption>(2):
        mLayout->startAnimCloseImpl_(isPlayPartsInOut_(), true);
        [[fallthrough]];
    case static_cast<OpenOption>(1):
        mLayout->startAnimOpenImpl_(isPlayPartsInOut_(), static_cast<LayoutEx::OpenAnim>(0), true);
        break;
    case static_cast<OpenOption>(3):
        mLayout->startAnimOpenImpl_(isPlayPartsInOut_(), static_cast<LayoutEx::OpenAnim>(1), true);
        break;
    case static_cast<OpenOption>(4):
        mLayout->startAnimOpenImpl_(true, static_cast<LayoutEx::OpenAnim>(2), true);
        break;
    default:
        break;
    }

    if (mEffectLinkUser != nullptr)
        mEffectLinkUser->activate();

    if (mSoundLink2User != nullptr) {
        mSoundLink2User->activate();
        if (option == static_cast<OpenOption>(1) || option == static_cast<OpenOption>(2))
            invokeSoundLink2Event_("open");
    }

    mOpenState = 1;
    mCloseResult = CloseResult::Closed;
    mButtonStateChanged = 0;
    doOpenStart_();
}

bool Screen::isOpenEnd_() {
    return mLayout->isAnimOpenEnd(isPlayPartsInOut_());
}

void Screen::openEnd_() {
    registerController_();
    mOpenState = 2;
    doOpenEnd_();
}

// NON_MATCHING: the original hands the close option itself to EffectUser::setIsActive, which
// ignores its argument; clang emits the explicit bool conversion instead.
void Screen::closeStart_(CloseOption option) {
    if (mEffectLinkUser != nullptr)
        mEffectLinkUser->setIsActive(static_cast<bool>(option));

    mCloseResult = CloseResult::Closed;

    switch (option) {
    case static_cast<CloseOption>(-4):
        mLayout->startAnimCloseImpl_(isPlayPartsInOut_(), true);
        break;
    case static_cast<CloseOption>(-3):
        mLayout->startAnimCloseImpl_(isPlayPartsInOut_(), false);
        return;
    case static_cast<CloseOption>(-2):
        mCloseResult = CloseResult::Hide;
        mLayout->startAnimCloseImpl_(isPlayPartsInOut_(), false);
        break;
    case static_cast<CloseOption>(-1):
        mLayout->startAnimCloseImpl_(isPlayPartsInOut_(), false);
        if (mSoundLink2User != nullptr)
            invokeSoundLink2Event_("close");
        break;
    default:
        break;
    }

    mOpenState = 3;
    unregisterController_();
    doCloseStart_();
}

bool Screen::isCloseEnd_() {
    return mLayout->isAnimCloseEnd(isPlayPartsInOut_());
}

void Screen::closeEnd_() {
    if (mSoundLink2User != nullptr)
        mSoundLink2User->deactivate();

    if (mCloseResult == CloseResult::Closed)
        mOpenState = 0;
    else if (mCloseResult == CloseResult::Hide)
        mCloseResult = CloseResult::Hidden;

    mOpenOption = 0;
    doCloseEnd_();

    if (mFlags & Flag_CaptureEnabled)
        IteratePaneForFreeCaptureTextureData(mLayout->GetPane(), mLayout);
}

void Screen::draw(const DrawInfoEx::RenderBufferInfo* info) {
    doDraw_(info);
}

const char* Screen::replacePartsLayoutName(const char* name, PartsEx* parts, LayoutEx* layout) {
    return name;
}

bool Screen::isEnableControl() const {
    return false;
}

const char* Screen::getLayoutName_() const {
    return nullptr;
}

const char* Screen::getMessageName_() const {
    return getLayoutName_();
}

const char* Screen::getArchiveName_() const {
    return getLayoutName_();
}

bool Screen::isPlayPartsInOut_() const {
    return false;
}

bool Screen::isDisallowHitLowerScreenOnButtonHit_() const {
    return true;
}

LayoutEx* Screen::doCreateLayout_(sead::Heap* heap) {
    return new (heap, 8) LayoutEx(this);
}

DrawInfoEx* Screen::doCreateDrawInfoEx_(sead::Heap* heap) {
    return new (heap, 16) DrawInfoEx;
}

ButtonGroup* Screen::doCreateButtonGroup_(sead::Heap* heap) {
    return new (heap, 8) ButtonGroup();
}

void Screen::doAfterBuildLayout_(sead::Heap* heap) {}

// NON_MATCHING: the compiler assigns the screen manager and draw info pointers to the opposite
// registers; the stores and the calls are identical.
void Screen::doSetupDrawInfo_() {
    mDrawInfo->mGraphicsResource = &mScreenMgr->mGraphicsResource;
    SetupDrawInfoOrtho(mDrawInfo, mLayout->GetSize());
    mScreenMgr->mConstantBuffer->setToDrawInfo(mDrawInfo);
}

// NON_MATCHING: the repository's ArcResourceMgr::findArcResource model carries an extra defaulted
// parameter, so the compiler sets up one more argument register before the archive lookup.
MultiArcResourceAccessor* Screen::doCreateResourceAccessor_(sead::Heap* heap) {
    auto* mgr = static_cast<ArcResourceMgr*>(mScreenMgr->mArcResourceMgr);
    auto* accessor = new (heap, 8) MultiArcResourceAccessor(mgr, mScreenMgr->mFontMgr);

    const ArcResourceMgr::ArcResource* archive = mgr->findArcResource(getArchiveName_());
    if (archive == nullptr)
        return nullptr;

    accessor->attachArchive(archive->mData,
                            reinterpret_cast<nn::gfx::ResTextureFile*>(archive->mFile));
    return accessor;
}

TagProcessor* Screen::doCreateTagProcessor_(sead::Heap* heap) {
    return new (heap, 8) TagProcessor(mScreenMgr->mMessageMgr, mScreenMgr->mFontMgr);
}

void Screen::doLoadResource_(sead::Heap* heap) {}

void Screen::doInitialize_(sead::Heap* heap) {}

void Screen::doOpenStart_() {}

void Screen::doOpenEnd_() {}

void Screen::doCloseStart_() {}

void Screen::doCloseEnd_() {}

bool Screen::isForceGlbMtxDirty_() const {
    return false;
}

f32 Screen::getAnimationStep_() const {
    return mScreenMgr->mAnimationStep;
}

void Screen::doDraw_(const DrawInfoEx::RenderBufferInfo* info) {
    if (!mIsInitialized)
        return;
    if (mIsDrawDisabled)
        return;
    if (mOpenState == 0)
        return;
    if (mCloseResult == CloseResult::Hidden)
        return;

    mDrawInfo->mRenderBufferInfo = info;
    mLayout->Draw(*mDrawInfo, *info->mDrawContext->getCommandBuffer());
    mDrawInfo->freeDynamicTexture();
    mDrawInfo->mRenderBufferInfo = nullptr;
}

void Screen::doButtonOnStart_(AnimButton* button) {}

void Screen::doButtonOnEnd_(AnimButton* button) {}

void Screen::doButtonOffStart_(AnimButton* button) {}

void Screen::doButtonOffEnd_(AnimButton* button) {}

void Screen::doButtonDownStart_(AnimButton* button) {}

void Screen::doButtonDownEnd_(AnimButton* button) {}

void Screen::doButtonCancelStart_(AnimButton* button) {}

void Screen::doButtonCancelEnd_(AnimButton* button) {}

ElinkSystem* Screen::getElinkSystem_() const {
    return nullptr;
}

const sead::PtrArray<xlink2::UserInstanceSLink>*
Screen::getSlink2ResourceList_(xlink2::UserInstanceSLink* instance) const {
    return nullptr;
}

s32 Screen::getSlink2LocalPropertyNum_() const {
    return 0;
}

void Screen::setSlink2PropertyDefinition_(xlink2::UserInstanceSLink* instance) {}

void Screen::setDrawUnitId_(s8 render_type) {
    mRenderType = render_type;

    mLayout->setDrawTargetAnim(mScreenMgr->mScreenFactory->getDrawTarget(render_type));

    if (mSoundLink2User != nullptr)
        mSoundLink2User->setDrawTarget(mScreenMgr->mScreenFactory->getDrawTarget(mRenderType));

    if (mScreenMgr->getRenderType(mScreenId) >= 0)
        mScreenMgr->activateScreen(mScreenId);
}

void Screen::requestCapture_() {
    mIsCaptureRequested = 1;
}

nn::ui2d::Pane* Screen::findPane_(const char* name) {
    return mLayout->GetPane()->FindPaneByName(name, true);
}

LayoutEx* Screen::findPartsLayout_(const char* name) {
    return mLayout->findPartsLayout(name);
}

// NON_MATCHING: clang devirtualises sead's inline string comparison, which calls
// assureTerminationImpl_() through the vtable in the original, so the SafeString temporaries and
// their virtual calls are elided; the search and the returned control are identical.
ControlBase* Screen::findControlWithParentParts_(const char* name, const char* parent_parts_name) {
    for (ControlBase& control : mControlList) {
        LayoutEx* parent = control.getLayout()->mParentLayout;
        if (sead::SafeString(name) == control.mName) {
            if (parent != nullptr && isNameEqual(parent_parts_name, parent->GetPane()->GetName()))
                return &control;
        }
    }
    return nullptr;
}

// NON_MATCHING: clang devirtualises sead's inline string comparison, which calls
// assureTerminationImpl_() through the vtable in the original, so the SafeString temporaries and
// their virtual calls are elided; the search and the returned control are identical.
ControlBase* Screen::findControlWithParentLayout_(const char* name, const LayoutEx* layout) {
    for (ControlBase& control : mControlList) {
        if (sead::SafeString(name) == control.mName && control.getLayout()->mParentLayout == layout)
            return &control;
    }
    return nullptr;
}

}  // namespace eui
