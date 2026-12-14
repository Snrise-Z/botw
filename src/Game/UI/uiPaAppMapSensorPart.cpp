#include "Game/UI/uiPaAppMapSensorPart.h"

#include "Game/UI/uiMapAppDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"

namespace uking::ui {

namespace {

/// The message set that the sensor's item descriptions are looked up in.
const sead::FixedSafeString<256> sMessageSetName("LayoutMsg/AppMap_00");

/// The pane that displays the search target's name.
const sead::FixedSafeString<64> sNameWidget("T_Name_00");

}  // namespace

PaAppMapSensorPart::Names PaAppMapSensorPart::sNames = {
    {},
    5,
    &sNames.mAnimName0,
    sead::SafeString("Born"),
    sead::SafeString("BornLoop"),
    sead::SafeString("BornMove"),
    sead::SafeString("IconChange"),
    sead::SafeString("BornBg"),
};

PaAppMapSensorPart::PaAppMapSensorPart(eui::LayoutEx* owner) : PartBase(owner) {}

PaAppMapSensorPart::~PaAppMapSensorPart() = default;

void PaAppMapSensorPart::init() {
    createAnimators();
}

void PaAppMapSensorPart::createAnimators() {
    if (mLayout)
        mAnimBorn = mLayout->createAnimatorAuto(getAnimName(0).cstr(), false);
    if (mLayout)
        mAnimBornLoop = mLayout->createAnimatorAuto(getAnimName(1).cstr(), false);
    if (mLayout)
        mAnimBornMove = mLayout->createAnimatorAuto(getAnimName(2).cstr(), false);
    if (mLayout)
        mAnimIconChange = mLayout->createAnimatorAuto(getAnimName(3).cstr(), false);
    if (mLayout)
        mAnimBornBg = mLayout->createAnimatorAuto(getAnimName(4).cstr(), false);
}

void PaAppMapSensorPart::refreshSensorDisplay() {
    updateSensorLevelAndModeAnims();
}

// NON_MATCHING: `MapAppDataMgr::getSheikSensorSearchMode()` is inlined here whereas the original
// calls the out-of-line getter; the values and calls are otherwise identical.
void PaAppMapSensorPart::updateSensorLevelAndModeAnims() {
    updateTargetNameText(0);

    if (mMode == 2) {
        if (mLayout) {
            if (MapAppDataMgr::instance()->getSheikSensorLevel() != -1)
                mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);
            else
                mLayout->startAnimCloseImpl_(false, true);
        }
    }

    switch (MapAppDataMgr::instance()->getSheikSensorSearchMode()) {
    case 0:
        mAnimIconChange->Stop(0.0f);
        break;
    case 1:
        mAnimIconChange->Stop(1.0f);
        break;
    case 2:
        mAnimIconChange->Stop(2.0f);
        break;
    }

    mAnimBorn->StopAtMin();
    mAnimBornBg->StopAtMin();
}

void PaAppMapSensorPart::resetDemoState() {
    mMode = 2;
    mDemoMoveStarted = false;
    mAnimBornLoop->StopAtMin();
}

void PaAppMapSensorPart::setSearchMode(s32 mode) {
    if (mMode == 2) {
        switch (mode) {
        case 0:
            mAnimIconChange->Stop(0.0f);
            break;
        case 1:
            mAnimIconChange->Stop(1.0f);
            break;
        case 2:
            mAnimIconChange->Stop(2.0f);
            break;
        }
    }

    updateTargetNameText(0);
}

// NON_MATCHING: `MapAppDataMgr::getSheikSensorSearchMode()` is inlined here whereas the original
// calls the out-of-line getter; the values and calls are otherwise identical.
void PaAppMapSensorPart::updateTargetNameText(s32 skip) {
    if (skip)
        return;

    if (MapAppDataMgr::instance()->getSheikSensorSearchMode() != 1)
        return;

    sead::FixedSafeString<64> actor_name;
    MapAppDataMgr::instance()->getSheikSensorSlot0ActorName(&actor_name);

    eui::MessageString message;
    getItemNameMessage(actor_name, message);
    setWidgetString_0(mLayout, sNameWidget, message);
}

void PaAppMapSensorPart::setDemoMode(s32 mode) {
    if (!mLayout)
        return;

    mLayout->startAnimCloseImpl_(false, true);

    switch (mode) {
    case 0:
        mAnimBorn->StopAtMin();
        mAnimIconChange->Stop(0.0f);
        break;
    case 1:
        mAnimBorn->StopAtMin();
        mAnimIconChange->Stop(1.0f);
        setWidgetString(mLayout, sNameWidget, sead::SafeString::cEmptyString);
        break;
    }

    if (MapAppDataMgr::instance()->isMapDemoType(3) ||
        MapAppDataMgr::instance()->isMapDemoType(4)) {
        mAnimBornBg->StopAtMax();
    }

    mAnimBornLoop->StopAtMin();
    mMode = mode;
}

void PaAppMapSensorPart::startDemoStepAnim(s32 step) {
    if (step == 0 || step == 1) {
        setSensorItemTexts(mMode);

        mAnimBorn->PlayAuto(1.0f);
        mAnimBornLoop->PlayAuto(1.0f);

        if (MapAppDataMgr::instance()->isMapDemoType(2))
            mAnimBornBg->PlayAuto(1.0f);
    }
}

void PaAppMapSensorPart::playDemoAnim(s32 step, f32 frame) {
    switch (step) {
    case 0:
        setSensorItemTexts(mMode);

        mAnimBorn->PlayAuto(frame);
        mAnimBornLoop->PlayAuto(frame);

        if (MapAppDataMgr::instance()->isMapDemoType(2))
            mAnimBornBg->PlayAuto(frame);
        break;
    case 1:
        mAnimBornMove->PlayAuto(frame);
        mDemoMoveStarted = true;
        break;
    }
}

// NON_MATCHING: the compiler places the temporary widget name string lower in the stack frame,
// which shifts every other local by 16 bytes, and schedules the unused leading argument of
// getSheikSensorItemMessageIds closer to the call; the call passes the mode in the second
// argument register and the ids array in the third, as the original does, and the instruction
// sequence and frame size are otherwise identical.
void PaAppMapSensorPart::setSensorItemTexts(s32 mode) {
    eui::MessageString message;

    {
        sead::FixedSafeString<64> item_name;
        switch (mode) {
        case 0:
            item_name.copy("Obj_SheikSensor");
            break;
        case 1:
            item_name.copy("Obj_SheikSensorLv2");
            break;
        }
        getItemNameMessage(item_name, message);
    }
    setWidgetString_0(mLayout, sead::SafeString("T_ItemName_00"), message);

    sead::FixedSafeString<256> ids[3];
    getSheikSensorItemMessageIds(&ids[2], mMode, ids);

    getMessage(sMessageSetName, ids[0], message);
    setWidgetString_0(mLayout, sead::SafeString("T_ItemSubTitle_00"), message);

    getMessage(sMessageSetName, ids[1], message);
    setWidgetString_0(mLayout, sead::SafeString("T_Caption_00"), message);

    getMessage(sMessageSetName, ids[2], message);
    setWidgetString_0(mLayout, sead::SafeString("T_DecoItemName_00"), message);
}

// NON_MATCHING: the compiler shrink-wraps the frame setup past the mode check and emits a direct
// return for the true paths instead of branching to a shared epilogue.
bool PaAppMapSensorPart::isDemoAnimEnd(s32 step) {
    if (mMode <= 1) {
        eui::Animator* animator;
        switch (step) {
        case 0:
            animator = mAnimBorn;
            break;
        case 1:
            if (!mDemoMoveStarted)
                return false;
            animator = mAnimBornMove;
            break;
        default:
            return true;
        }

        return animator->mFrame == static_cast<f32>(animator->GetFrameSize());
    }

    return true;
}

void PaAppMapSensorPart::updateDemoClose(s32 step) {
    if (step != 1)
        return;
    if (!mDemoMoveStarted)
        return;
    if (!mLayout)
        return;
    if (!mLayout->isAnimCloseEnd(false))
        return;
    if (!mAnimBornMove)
        return;
    if (mAnimBornMove->mFrame >= 15.0f)
        mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);
}

void PaAppMapSensorPart::onOpenStart() {
    if (mMode == 2)
        return;

    mLayout->startAnimCloseImpl_(false, true);
}

void PaAppMapSensorPart::onScreenOpenStart() {
    updateSensorLevelAndModeAnims();
}

void PaAppMapSensorPart::onScreenCloseEnd() {
    mMode = 2;
    mDemoMoveStarted = false;
    mAnimBornLoop->StopAtMin();
}

}  // namespace uking::ui
