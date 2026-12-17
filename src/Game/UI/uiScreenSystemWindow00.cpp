#include "Game/UI/uiScreenSystemWindow00.h"

#include <math/seadMatrix.h>
#include <nn/ui2d/ui2d_Pane.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Scene/gameStageInfo.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiUIController.h"

namespace uking::ui {

namespace {

/// The name of the window's layout.
const sead::SafeString sLayoutName("SystemWindow_00");

/// The message set that the window's button and text messages are looked up in.
const sead::SafeString sMessageSet("LayoutMsg/SystemWindow_00");

/// The command selected by the last button press, read by the window's user.
s32 sCommandResult;

}  // namespace

ScreenSystemWindow00::ScreenSystemWindow00() {}

ScreenSystemWindow00::~ScreenSystemWindow00() {}

const char* ScreenSystemWindow00::getLayoutName_() const {
    return sLayoutName.cstr();
}

void ScreenSystemWindow00::initializeImpl(sead::Heap* heap) {
    mTypeAnimator = mLayout->tryCreateAnimatorAuto("Type", false);
    mDefaultAnimatorIn = mLayout->mAnimatorIn;
    mDefaultAnimatorOut = mLayout->mAnimatorOut;
    mInLongAnimator = mLayout->tryCreateAnimatorAuto("InLong", false);
    mOutLongAnimator = mLayout->tryCreateAnimatorAuto("OutLong", false);
    mRootLayout = mLayout;
    mButtonC00Layout = findPartsLayout_("Pa_BtnC_00");
    mButtonL00Layout = findPartsLayout_("Pa_BtnL_00");
    mButtonR00Layout = findPartsLayout_("Pa_BtnR_00");
    mButton00Layout = findPartsLayout_("Pa_Btn_00");
    mButton01Layout = findPartsLayout_("Pa_Btn_01");
    mButton02Layout = findPartsLayout_("Pa_Btn_02");
    mButton03Layout = findPartsLayout_("Pa_Btn_03");
    mButtonsByTag[ButtonIndex_L00] = mButtonGroup->FindButtonByName("Pa_BtnL_00");
    mButtonsByTag[ButtonIndex_R00] = mButtonGroup->FindButtonByName("Pa_BtnR_00");
    mButtonsByTag[ButtonIndex_C00] = mButtonGroup->FindButtonByName("Pa_BtnC_00");
    mButtonsByTag[ButtonIndex_00] = mButtonGroup->FindButtonByName("Pa_Btn_00");
    mButtonsByTag[ButtonIndex_01] = mButtonGroup->FindButtonByName("Pa_Btn_01");
    mButtonsByTag[ButtonIndex_02] = mButtonGroup->FindButtonByName("Pa_Btn_02");
    mButtonsByTag[ButtonIndex_03] = mButtonGroup->FindButtonByName("Pa_Btn_03");
    mButtonGroup->SetDecisionButtons();
}

void ScreenSystemWindow00::onUpdate() {
    if ((mFlags & 0x40) && getActiveControlIfAny(this) != nullptr && mUIController != nullptr &&
        mUIController->isTrig(1)) {
        mDecideButtonPressed = true;
    }

    if ((mFlags & 0x40) && getActiveControlIfAny(this) != nullptr && mUIController != nullptr &&
        mUIController->isBoxCursorActive_()) {
        mCancelButtonPressed = true;
    }

    if (mScreenType == 1 && (mButtonGroup->mFlags & eui::ButtonGroup::Flag_InputEnabled) != 0 &&
        isOpened() && (mFlags & 0x40) && getActiveControlIfAny(this) != nullptr &&
        mUIController != nullptr && mUIController->isBoxCursorActive_()) {
        inactivateBoxCursor_();
        if (eui::AnimButton* button = mButtonsByTag[mCancelButtonIndex - cButtonTagFirst]) {
            button->DownOff(false);
            return;
        }
        close(static_cast<eui::Screen::CloseOption>(-1));
    }
}

// NON_MATCHING: codegen only; the screen type is tested with the inverse condition and the value
// of the static is written through a base-plus-offset address instead of the global pointer table.
void ScreenSystemWindow00::onOpenStart() {
    sCommandResult = 13;

    setPrimaryBoxCursorNode_(findBoxCursorNodeByTag_(mDecideButtonIndex));
    mBoxCursorNode = nullptr;
    requestCapture_();
    registerController_();

    if (mScreenType == 1)
        mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;
    else
        mButtonGroup->mFlags |= eui::ButtonGroup::Flag_InputEnabled;
}

// NON_MATCHING: codegen only; the button index is kept in a callee-saved slot instead of being
// reloaded after the call, which also changes the stack frame.
void ScreenSystemWindow00::onOpenEnd() {
    if (mScreenType != 1)
        return;

    s32 button_index;
    if (mCancelButtonPressed && mCancelButtonIndex >= cButtonTagFirst) {
        inactivateBoxCursor_();
        button_index = mCancelButtonIndex;
    } else if (mDecideButtonPressed && mDecideButtonIndex >= cButtonTagFirst) {
        inactivateBoxCursor_();
        button_index = mDecideButtonIndex;
    } else {
        mButtonGroup->mFlags |= eui::ButtonGroup::Flag_InputEnabled;
        return;
    }

    mButtonsByTag[button_index - cButtonTagFirst]->DownOff(false);
}

// NON_MATCHING: codegen only; the mode is reloaded instead of being cached in a scratch slot and
// the two mode tests are ordered the other way round.
void ScreenSystemWindow00::onButtonDownStart(eui::AnimButton* button) {
    mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;

    if (button->mTag == mCancelButtonIndex) {
        if (mMode == 10 || mMode == 12)
            invokeSoundLink2Event_("mc_Decide");
        else
            invokeSoundLink2Event_("mc_Cancel");
    } else if (button->mTag == cButtonTagFirst + ButtonIndex_01 && mMode == 6) {
        invokeSoundLink2Event_("mc_DecideOnlyKioku");
    } else if (button->mTag == cButtonTagFirst + ButtonIndex_02 && mMode == 3) {
        invokeSoundLink2Event_("mc_DecideOnlyTaberu");
    } else {
        invokeSoundLink2Event_("mc_Decide");
    }

    if (button->mTag == cButtonTagFirst + ButtonIndex_R00 && mMode == 7)
        invokeSoundLink2Event_("mc_GameStart");
}

// NON_MATCHING: codegen only; the mode set is tested as a bit mask instead of a chain of
// comparisons and the value of the static is materialised differently.
void ScreenSystemWindow00::onButtonDownEnd(eui::AnimButton* button) {
    if (button->IsPlayDisableAnim()) {
        mButtonGroup->mFlags |= eui::ButtonGroup::Flag_InputEnabled;
        return;
    }

    switch (button->mTag) {
    case cButtonTagFirst + ButtonIndex_C00:
        sCommandResult = 2;
        break;
    case cButtonTagFirst + ButtonIndex_L00:
        sCommandResult = 1;
        break;
    case cButtonTagFirst + ButtonIndex_R00:
        sCommandResult = 0;
        break;
    case cButtonTagFirst + ButtonIndex_00:
    case cButtonTagFirst + ButtonIndex_03:
        sCommandResult = 3;
        break;
    case cButtonTagFirst + ButtonIndex_01:
        if (mMode == 2 || mMode == 3) {
            if (!mIsFoodItem) {
                if ((mButtonsByTag[ButtonIndex_02]->mFlags & eui::ButtonBase::Flag_Active) == 0)
                    sCommandResult = mCommandType;
                else
                    sCommandResult = 7;
            } else {
                sCommandResult = 0xb;
            }
        } else if (mMode == 6) {
            sCommandResult = 0;
        } else if ((mButtonsByTag[ButtonIndex_02]->mFlags & eui::ButtonBase::Flag_Active) == 0) {
            if (mMode == 4)
                sCommandResult = 8;
            else if (mMode == 0xd)
                sCommandResult = 0xc;
            else
                sCommandResult = 9;
        } else {
            sCommandResult = 10;
        }
        break;
    case cButtonTagFirst + ButtonIndex_02:
        if (mMode == 2 || mMode == 3) {
            sCommandResult = mCommandType;
        } else if (mMode == 4) {
            sCommandResult = 8;
        } else {
            sCommandResult = 9;
        }
        break;
    default:
        break;
    }

    if (sCommandResult != 0 || !(mMode == 1 || mMode == 7 || mMode == 11 || mMode == 14)) {
        close(static_cast<eui::Screen::CloseOption>(-1));
    }
}

// NON_MATCHING: codegen only; the compiler emits the two mode comparisons in the opposite order,
// the value that is selected is the same.
void ScreenSystemWindow00::setupOneButtonLayout(const eui::MessageString& text,
                                                const eui::MessageString& button) {
    mDecideButtonIndex = 0x58;
    mCancelButtonIndex = (mMode == 12 || mMode == 10) ? 0x59 : 0x58;

    mTypeAnimator->Stop(0.0f);

    if (mRootLayout != nullptr && mButtonC00Layout != nullptr) {
        setWidgetString_0(mRootLayout, "T_Text_00", text);
        setWidgetString_0(mButtonC00Layout, "T_Btn_00", button);
    }

    if (mButtonsByTag[ButtonIndex_L00] != nullptr && mButtonsByTag[ButtonIndex_R00] != nullptr &&
        mButtonsByTag[ButtonIndex_C00] != nullptr) {
        mButtonsByTag[ButtonIndex_L00]->SetActive(false);
        mButtonsByTag[ButtonIndex_R00]->SetActive(false);
        mButtonsByTag[ButtonIndex_C00]->SetActive(true);
        mButtonsByTag[ButtonIndex_00]->SetActive(false);
        mButtonsByTag[ButtonIndex_01]->SetActive(false);
        mButtonsByTag[ButtonIndex_02]->SetActive(false);
        mButtonsByTag[ButtonIndex_03]->SetActive(false);
    }
}

void ScreenSystemWindow00::setupTwoButtonLayout(const eui::MessageString& text,
                                                const eui::MessageString& button1,
                                                const eui::MessageString& button2) {
    mDecideButtonIndex = 0x59;
    mCancelButtonIndex = 0x59;

    mTypeAnimator->Stop(1.0f);

    if (mRootLayout != nullptr && mButtonL00Layout != nullptr && mButtonR00Layout != nullptr) {
        setWidgetString_0(mRootLayout, "T_Text_00", text);
        setWidgetString_0(mButtonL00Layout, "T_Btn_00", button1);
        setWidgetString_0(mButtonR00Layout, "T_Btn_00", button2);
    }

    if (mButtonsByTag[ButtonIndex_L00] != nullptr && mButtonsByTag[ButtonIndex_R00] != nullptr &&
        mButtonsByTag[ButtonIndex_C00] != nullptr) {
        mButtonsByTag[ButtonIndex_L00]->SetActive(true);
        mButtonsByTag[ButtonIndex_R00]->SetActive(true);
        mButtonsByTag[ButtonIndex_C00]->SetActive(false);
        mButtonsByTag[ButtonIndex_00]->SetActive(false);
        mButtonsByTag[ButtonIndex_01]->SetActive(false);
        mButtonsByTag[ButtonIndex_02]->SetActive(false);
        mButtonsByTag[ButtonIndex_03]->SetActive(false);
    }
}

// NON_MATCHING: purely codegen differences. The two inventory cases (modes 2/3 and 4/13) and the
// case 9 epilogue block are laid out in a different order, but the same instructions are emitted.
void ScreenSystemWindow00::setupButtonsForModeWithDefaultMsg(s32 mode,
                                                             const sead::SafeString& defaultMsg,
                                                             PouchItem* item) {
    mDecideButtonPressed = false;
    mCancelButtonPressed = false;
    mDecideButtonIndex = -1;
    mCancelButtonIndex = -1;
    mItem = nullptr;

    mButtonsByTag[ButtonIndex_C00]->PlayDisableAnim(false);

    if (nn::ui2d::Pane* pane = findPane_("N_TypeBtn_00"))
        pane->Show();

    mMode = mode;

    switch (mode) {
    case 0: {
        sead::FixedSafeString<64> textId("0019");
        sead::FixedSafeString<64> buttonId("0004");
        eui::MessageString text;
        eui::MessageString button;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, buttonId, button);
        setupOneButtonLayout(text, button);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 1: {
        sead::FixedSafeString<64> textId("0030");
        sead::FixedSafeString<64> button1Id("0004");
        sead::FixedSafeString<64> button2Id("0031");
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 2:
    case 3:
        updateInventoryItemCommandButtonsByItemType(item->getName(), item);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    case 4:
    case 13:
        updateInventoryUnequippedItemCommandButtons(item->getName());
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    case 5:
        updateInventoryEquippedItemCommandButtons(item->getName());
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    case 6:
        updateInventoryFlashbackItemCommandButtons();
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    case 7: {
        sead::FixedSafeString<64> textId("0058");
        sead::FixedSafeString<64> button1Id("0004");
        sead::FixedSafeString<64> button2Id("0059");
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 8: {
        sead::FixedSafeString<64> textId("0062");
        sead::FixedSafeString<64> button1Id("0004");
        sead::FixedSafeString<64> button2Id("0063");
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 9: {
        sead::FixedSafeString<64> textId("0064");
        sead::FixedSafeString<64> button1Id("0004");
        sead::FixedSafeString<64> button2Id("0065");
        if (ksys::aoc::Manager::instance()->getVersion() == 0)
            textId.format("0068");
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 10: {
        sead::FixedSafeString<64> textId("0066");
        sead::FixedSafeString<64> buttonId("0067");
        eui::MessageString text;
        eui::MessageString button;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, buttonId, button);
        setupOneButtonLayout(text, button);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 11: {
        sead::FixedSafeString<64> textId("0069");
        sead::FixedSafeString<64> button1Id("0004");
        sead::FixedSafeString<64> button2Id("0031");
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 12: {
        sead::FixedSafeString<64> textId("0074");
        sead::FixedSafeString<64> buttonId("0031");
        eui::MessageString text;
        eui::MessageString button;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, buttonId, button);
        setupOneButtonLayout(text, button);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 14: {
        sead::FixedSafeString<64> textId("0075");
        sead::FixedSafeString<64> button1Id("0004");
        sead::FixedSafeString<64> button2Id("0031");
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    default:
        break;
    }

    if (mTypeAnimator) {
        const f32 frame = mTypeAnimator->mFrame;
        if (frame == 0.0f || frame == 1.0f || frame == 2.0f) {
            mLayout->mAnimatorIn = mInLongAnimator;
            mLayout->mAnimatorOut = mOutLongAnimator;
        } else {
            mLayout->mAnimatorIn = mDefaultAnimatorIn;
            mLayout->mAnimatorOut = mDefaultAnimatorOut;
        }
    }
}

// NON_MATCHING: codegen only; the message-id parameters are assigned to different callee-saved
// slots and the message set is addressed directly instead of through the global pointer table.
void ScreenSystemWindow00::setupButtonsForMode(s32 mode, const sead::SafeString& textId,
                                               const sead::SafeString& button1Id,
                                               const sead::SafeString& button2Id,
                                               const sead::SafeString& defaultMsg,
                                               PouchItem* item) {
    mDecideButtonPressed = false;
    mCancelButtonPressed = false;
    mDecideButtonIndex = -1;
    mCancelButtonIndex = -1;
    mItem = nullptr;

    mButtonsByTag[ButtonIndex_C00]->PlayDisableAnim(false);

    if (nn::ui2d::Pane* pane = findPane_("N_TypeBtn_00"))
        pane->Show();

    mMode = mode;

    switch (mode) {
    case 0:
    case 10:
    case 12: {
        eui::MessageString text;
        eui::MessageString button;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button);
        setupOneButtonLayout(text, button);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 1:
    case 7:
    case 8:
    case 9:
    case 11:
    case 14: {
        eui::MessageString text;
        eui::MessageString button1;
        eui::MessageString button2;
        getMessage(sMessageSet, textId, text);
        getMessage(sMessageSet, button1Id, button1);
        getMessage(sMessageSet, button2Id, button2);
        setupTwoButtonLayout(text, button1, button2);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    }
    case 2:
    case 3:
        updateInventoryItemCommandButtonsByItemType(item->getName(), item);
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    case 4:
    case 13:
        updateInventoryUnequippedItemCommandButtons(item->getName());
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    case 5:
        updateInventoryEquippedItemCommandButtons(item->getName());
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    case 6:
        updateInventoryFlashbackItemCommandButtons();
        open(static_cast<eui::Screen::OpenOption>(1));
        break;
    default:
        break;
    }

    if (mTypeAnimator) {
        const f32 frame = mTypeAnimator->mFrame;
        if (frame == 0.0f || frame == 1.0f || frame == 2.0f) {
            mLayout->mAnimatorIn = mInLongAnimator;
            mLayout->mAnimatorOut = mOutLongAnimator;
        } else {
            mLayout->mAnimatorIn = mDefaultAnimatorIn;
            mLayout->mAnimatorOut = mDefaultAnimatorOut;
        }
    }
}

// NON_MATCHING: codegen only. The same calls are made with the same arguments in the same order,
// but the original keeps some of the flags in local stack slots and tests them one after another,
// while here the compiler keeps more of them in callee-saved registers and combines the boolean
// operands without branching; the shared tails of the message lookups are also laid out in a
// different order.
void ScreenSystemWindow00::updateInventoryUnequippedItemCommandButtons(
    const sead::SafeString& name) {
    al::ByamlIter iter;
    auto* info_data = ksys::act::InfoData::instance();
    info_data->getActorIter(&iter, name.cstr(), true);
    const PouchItemType item_type = PauseMenuDataMgr::getType(name, &iter);

    // Whether the player is in a state that allows equipment changes. False if there is no player.
    bool equip_change_allowed = false;
    // Whether the player's state blocks the weapon commands. True if there is no player.
    bool weapon_commands_blocked = true;
    auto* player_info = act::PlayerInfo::instance();
    if (player_info != nullptr) {
        if (auto* player = player_info->getPlayer()) {
            equip_change_allowed = !player->isEquipChangeBlocked();
            weapon_commands_blocked =
                isPouchItemWeapon(item_type) && (player->mPlayerFlags5 & 0x4) != 0;
        }
    }

    if (mButtonsByTag[ButtonIndex_L00] != nullptr && mButtonsByTag[ButtonIndex_R00] != nullptr &&
        mButtonsByTag[ButtonIndex_C00] != nullptr) {
        mButtonsByTag[ButtonIndex_L00]->SetActive(false);
        mButtonsByTag[ButtonIndex_R00]->SetActive(false);
        mButtonsByTag[ButtonIndex_C00]->SetActive(false);
    }

    if (iter.isValid() && info_data->hasTag(iter, 0x9723a5b4)) {
        // The item cannot be equipped, so only the "do nothing" and cancel commands are shown.
        mTypeAnimator->Stop(5.0f);
        mDecideButtonIndex = 0x5c;
        mCancelButtonIndex = 0x5b;

        const bool change_equip_prohibited = ksys::gdt::getFlag_ChangeEquipProhibition(false);

        eui::MessageString msg;
        sead::FixedSafeString<6> text_id("0048");
        sead::FixedSafeString<6> button_id("0004");
        getMessage(sMessageSet, text_id, msg);
        if (mButton01Layout != nullptr)
            setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
        getMessage(sMessageSet, button_id, msg);
        if (mButton00Layout != nullptr)
            setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

        if (mButtonsByTag[ButtonIndex_00] == nullptr || mButtonsByTag[ButtonIndex_01] == nullptr ||
            mButtonsByTag[ButtonIndex_02] == nullptr || mButtonsByTag[ButtonIndex_03] == nullptr)
            return;

        mButtonsByTag[ButtonIndex_03]->SetActive(false);
        mButtonsByTag[ButtonIndex_02]->SetActive(false);
        mButtonsByTag[ButtonIndex_01]->SetActive(true);
        mButtonsByTag[ButtonIndex_01]->PlayDisableAnim(weapon_commands_blocked ||
                                                       change_equip_prohibited);
        mButtonsByTag[ButtonIndex_00]->SetActive(true);
        mButtonsByTag[ButtonIndex_00]->PlayDisableAnim(false);
        return;
    }

    if (iter.isValid() && info_data->hasTag(iter, 0x4cda771b)) {
        // The item can be put down; the command is only available when the player is allowed to
        // carry another item.
        mTypeAnimator->Stop(5.0f);
        mDecideButtonIndex = 0x5c;
        mCancelButtonIndex = 0x5b;

        bool can_carry = false;
        auto* player = player_info != nullptr ? player_info->getPlayer() : nullptr;
        if (player != nullptr) {
            can_carry = !player->isInHoldBlockingState();
            // The original queries this flag without using the result.
            player->isUsingRuneMaybe();
        }

        bool carry_blocked = true;
        if (PauseMenuDataMgr::instance()->getItemCount(name, true) != 0 && can_carry &&
            PauseMenuDataMgr::instance()->canGrabAnotherItem() &&
            !(iter.isValid() && info_data->hasTag(iter, 0x80e484a4)))
            carry_blocked = isOpenedMessageGet();

        const bool carry_prohibited = ksys::gdt::getFlag_CarryProhibition(false);

        eui::MessageString msg;
        sead::FixedSafeString<6> text_id("0071");
        sead::FixedSafeString<6> button_id("0004");
        getMessage(sMessageSet, text_id, msg);
        if (mButton01Layout != nullptr)
            setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
        getMessage(sMessageSet, button_id, msg);
        if (mButton00Layout != nullptr)
            setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

        if (mButtonsByTag[ButtonIndex_00] == nullptr || mButtonsByTag[ButtonIndex_01] == nullptr ||
            mButtonsByTag[ButtonIndex_02] == nullptr || mButtonsByTag[ButtonIndex_03] == nullptr)
            return;

        mButtonsByTag[ButtonIndex_03]->SetActive(false);
        mButtonsByTag[ButtonIndex_02]->SetActive(false);
        mButtonsByTag[ButtonIndex_01]->SetActive(true);

        bool cannot_save = false;
        bool too_far_from_save_pos = false;
        bool in_water = false;
        if (auto* save_check_player = player_info != nullptr ? player_info->getPlayer() : nullptr) {
            ksys::phys::SphereCast cast(
                ksys::phys::ContactLayer::EntityPlayer, ksys::phys::GroundHit::HitAll, nullptr,
                0x80, ksys::phys::ShapeCast::Mode::StopAtFirstHit, sead::Vector3f::zero, 0.35f,
                sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);

            const sead::Vector3f pos = save_check_player->getMtx().getTranslation();

            sead::Vector3f save_pos(0.0f, 0.0f, 0.0f);
            ksys::gdt::getFlag_PlayerSavePos(&save_pos, false);

            // Cast down around the save position to check that the player is on the ground.
            cast.setStartAndEnd(save_pos + sead::Vector3f(0.0f, 1.45f, 0.0f),
                                save_pos + sead::Vector3f(0.0f, 0.45f, 0.0f));

            auto* contact_point_info = cast.getContactPointInfo();
            contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityGround);
            contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);
            contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundRough);
            contact_point_info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundSmooth);

            ksys::phys::ShapeCast& shape_cast = cast;
            cannot_save = shape_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes);

            const f32 dx = pos.x - save_pos.x;
            const f32 dz = pos.z - save_pos.z;
            too_far_from_save_pos = dx * dx + dz * dz > 1600.0f;

            // Cast down through the player to check that they are not standing in water.
            ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
            query.setStartAndEnd(pos + sead::Vector3f(0.0f, 1.8f, 0.0f), pos);
            query.enableLayer(ksys::phys::ContactLayer::EntityWater);
            in_water = query.worldRayCast(ksys::phys::ContactLayerType::Entity);
        }

        bool disabled = true;
        if (!carry_blocked && !carry_prohibited) {
            if (StageInfo::getCurrentMapType() == "MainField") {
                if (!cannot_save && !too_far_from_save_pos && !in_water)
                    disabled = ksys::gdt::isSaveProhibited();
            }
        }

        mButtonsByTag[ButtonIndex_01]->PlayDisableAnim(disabled);
        mButtonsByTag[ButtonIndex_00]->SetActive(true);
        mButtonsByTag[ButtonIndex_00]->PlayDisableAnim(false);
        return;
    }

    if (item_type > PouchItemType::Shield || item_type == PouchItemType::Arrow) {
        // Items that cannot be equipped only have two commands.
        mTypeAnimator->Stop(5.0f);
        mDecideButtonIndex = 0x5c;
        mCancelButtonIndex = 0x5b;

        const bool change_equip_prohibited = ksys::gdt::getFlag_ChangeEquipProhibition(false);

        eui::MessageString msg;
        sead::FixedSafeString<6> text_id("0027");
        sead::FixedSafeString<6> button_id("0004");
        getMessage(sMessageSet, text_id, msg);
        if (mButton01Layout != nullptr)
            setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
        getMessage(sMessageSet, button_id, msg);
        if (mButton00Layout != nullptr)
            setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

        if (mButtonsByTag[ButtonIndex_00] == nullptr || mButtonsByTag[ButtonIndex_01] == nullptr ||
            mButtonsByTag[ButtonIndex_02] == nullptr || mButtonsByTag[ButtonIndex_03] == nullptr)
            return;

        mButtonsByTag[ButtonIndex_03]->SetActive(false);
        mButtonsByTag[ButtonIndex_02]->SetActive(false);
        mButtonsByTag[ButtonIndex_01]->SetActive(true);
        mButtonsByTag[ButtonIndex_01]->PlayDisableAnim(weapon_commands_blocked ||
                                                       change_equip_prohibited);
        mButtonsByTag[ButtonIndex_00]->SetActive(true);
        mButtonsByTag[ButtonIndex_00]->PlayDisableAnim(false);
        return;
    }

    // Weapons that can be equipped get an additional command.
    mTypeAnimator->Stop(6.0f);
    mDecideButtonIndex = 0x5d;
    mCancelButtonIndex = 0x5b;

    bool change_equip_prohibited = ksys::gdt::getFlag_ChangeEquipProhibition(false);
    bool trash_prohibited = ksys::gdt::getFlag_TrashProhibition(false) || isOpenedMessageGet();
    const bool cannot_be_dropped = iter.isValid() && info_data->hasTag(iter, 0x4850af43);

    if (isPlayerWeaponOneHitObliterator()) {
        if (name == "Weapon_Sword_502") {
            change_equip_prohibited = true;
            trash_prohibited = true;
        } else if (item_type == PouchItemType::Sword) {
            change_equip_prohibited = true;
        }
    }

    eui::MessageString msg;
    sead::FixedSafeString<6> text_id("0027");
    sead::FixedSafeString<6> button1_id("0029");
    sead::FixedSafeString<6> button2_id("0004");
    getMessage(sMessageSet, text_id, msg);
    if (mButton02Layout != nullptr)
        setWidgetString_0(mButton02Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, button1_id, msg);
    if (mButton01Layout != nullptr)
        setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, button2_id, msg);
    if (mButton00Layout != nullptr)
        setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

    if (mButtonsByTag[ButtonIndex_00] == nullptr || mButtonsByTag[ButtonIndex_01] == nullptr ||
        mButtonsByTag[ButtonIndex_02] == nullptr || mButtonsByTag[ButtonIndex_03] == nullptr)
        return;

    mButtonsByTag[ButtonIndex_03]->SetActive(false);
    mButtonsByTag[ButtonIndex_02]->SetActive(true);
    mButtonsByTag[ButtonIndex_02]->PlayDisableAnim(weapon_commands_blocked ||
                                                   change_equip_prohibited);
    mButtonsByTag[ButtonIndex_01]->SetActive(true);
    mButtonsByTag[ButtonIndex_01]->PlayDisableAnim(weapon_commands_blocked || cannot_be_dropped ||
                                                   trash_prohibited || !equip_change_allowed);
    mButtonsByTag[ButtonIndex_00]->SetActive(true);
    mButtonsByTag[ButtonIndex_00]->PlayDisableAnim(false);
}

void ScreenSystemWindow00::updateInventoryItemCommandButtonsByItemType(const sead::SafeString& name,
                                                                       PouchItem* item) {
    mItem = item;
    mIsFoodItem = false;

    const PouchItemType item_type = PauseMenuDataMgr::getType(name, nullptr);
    switch (item_type) {
    case PouchItemType::Material:
        updateInventoryMaterialCommandButtons(name);
        break;
    case PouchItemType::Food:
        if (ksys::act::InfoData::instance()->hasTag(name.cstr(), 0x812ee444)) {
            updateInventoryRoastFoodCommandButtons(name);
        } else {
            mIsFoodItem = true;
            updateInventoryFoodCommandButtons(name);
        }
        break;
    default:
        updateInventoryOtherItemCommandButtons(name);
        break;
    }

    if (mButtonsByTag[ButtonIndex_L00] != nullptr && mButtonsByTag[ButtonIndex_R00] != nullptr &&
        mButtonsByTag[ButtonIndex_C00] != nullptr) {
        mButtonsByTag[ButtonIndex_L00]->SetActive(false);
        mButtonsByTag[ButtonIndex_R00]->SetActive(false);
        mButtonsByTag[ButtonIndex_C00]->SetActive(false);
    }
}

// NON_MATCHING: codegen only; the two player flags are queried with separate branches instead of
// being combined, and the info-data pointer and the static addresses are materialised differently.
void ScreenSystemWindow00::updateInventoryMaterialCommandButtons(const sead::SafeString& name) {
    al::ByamlIter iter;
    auto* info_data = ksys::act::InfoData::instance();
    info_data->getActorIter(&iter, name.cstr(), true);
    const bool has_eat_tag = iter.isValid() && info_data->hasTag(iter, 0xdac84a6c);

    bool hold_allowed = false;
    bool rune_flag = false;
    auto* player_info = act::PlayerInfo::instance();
    if (player_info != nullptr) {
        if (auto* player = player_info->getPlayer()) {
            hold_allowed = !player->isInHoldBlockingState();
            rune_flag = !player->isUsingRuneMaybe();
        }
    }

    mTypeAnimator->Stop(6.0f);

    auto* pouch_mgr = PauseMenuDataMgr::instance();
    const s32 item_count = pouch_mgr->getItemCount(name, true);
    const bool nothing_grabbed = pouch_mgr->isNothingBeingGrabbed();

    bool cannot_use = true;
    if (item_count != 0 && rune_flag && nothing_grabbed)
        cannot_use = !(iter.isValid() && info_data->hasTag(iter, 0x14185415));

    bool cannot_carry = true;
    if (item_count != 0 && hold_allowed) {
        if (pouch_mgr->canGrabAnotherItem() &&
            !(iter.isValid() && info_data->hasTag(iter, 0x80e484a4))) {
            if (isOpenedMessageGet())
                cannot_carry = true;
            else
                cannot_carry = PlayerCarryBoxMgr::instance()->isInactive();
        }
    }

    mDecideButtonIndex = 0x5d;
    mCancelButtonIndex = 0x5b;

    const bool use_prohibited = has_eat_tag ? ksys::gdt::getFlag_EatProhibition(false) :
                                              ksys::gdt::getFlag_UseProhibition(false);
    const bool carry_prohibited = ksys::gdt::getFlag_CarryProhibition(false);

    eui::MessageString msg;
    if (iter.isValid() && info_data->hasTag(iter, 0xd75da434)) {
        getMessage(sMessageSet, "0040", msg);
        mCommandType = 6;
    } else if (has_eat_tag) {
        getMessage(sMessageSet, "0032", msg);
        mCommandType = 5;
    } else {
        getMessage(sMessageSet, "0024", msg);
        mCommandType = 4;
    }

    sead::FixedSafeString<6> text_id("0025");
    sead::FixedSafeString<6> button_id("0004");
    if (mButton02Layout != nullptr)
        setWidgetString_0(mButton02Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, text_id, msg);
    if (mButton01Layout != nullptr)
        setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, button_id, msg);
    if (mButton00Layout != nullptr)
        setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

    if (mButtonsByTag[ButtonIndex_00] == nullptr || mButtonsByTag[ButtonIndex_01] == nullptr ||
        mButtonsByTag[ButtonIndex_02] == nullptr || mButtonsByTag[ButtonIndex_03] == nullptr)
        return;

    mButtonsByTag[ButtonIndex_03]->SetActive(false);
    mButtonsByTag[ButtonIndex_02]->SetActive(true);
    mButtonsByTag[ButtonIndex_02]->PlayDisableAnim(cannot_use || use_prohibited);
    mButtonsByTag[ButtonIndex_01]->SetActive(true);
    mButtonsByTag[ButtonIndex_01]->PlayDisableAnim(cannot_carry || carry_prohibited);
    mButtonsByTag[ButtonIndex_00]->SetActive(true);
}

// NON_MATCHING: codegen only; the info-data pointer and the flags live in different registers and
// slots, and the static addresses are materialised differently.
void ScreenSystemWindow00::updateInventoryRoastFoodCommandButtons(const sead::SafeString& name) {
    al::ByamlIter iter;
    auto* info_data = ksys::act::InfoData::instance();
    info_data->getActorIter(&iter, name.cstr(), true);

    bool rune_flag = true;
    auto* player_info = act::PlayerInfo::instance();
    if (player_info != nullptr) {
        if (auto* player = player_info->getPlayer())
            rune_flag = player->isUsingRuneMaybe();
    }

    mTypeAnimator->Stop(5.0f);

    auto* pouch_mgr = PauseMenuDataMgr::instance();
    const bool nothing_grabbed = pouch_mgr->isNothingBeingGrabbed();

    bool cannot_carry = true;
    if (!rune_flag && nothing_grabbed) {
        if (iter.isValid())
            cannot_carry = !info_data->hasTag(iter, 0x14185415);
    }

    const bool has_eat_tag = iter.isValid() && info_data->hasTag(iter, 0xdac84a6c);
    mDecideButtonIndex = 0x5c;
    mCancelButtonIndex = 0x5b;
    const bool use_prohibited = has_eat_tag ? ksys::gdt::getFlag_EatProhibition(false) :
                                              ksys::gdt::getFlag_UseProhibition(false);

    eui::MessageString msg;
    if (iter.isValid() && info_data->hasTag(iter, 0xd75da434)) {
        getMessage(sMessageSet, "0040", msg);
        mCommandType = 6;
    } else if (has_eat_tag) {
        getMessage(sMessageSet, "0032", msg);
        mCommandType = 5;
    } else {
        getMessage(sMessageSet, "0024", msg);
        mCommandType = 4;
    }

    sead::FixedSafeString<6> button_id("0004");
    if (mButton01Layout != nullptr)
        setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, button_id, msg);
    if (mButton00Layout != nullptr)
        setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

    if (mButtonsByTag[ButtonIndex_00] == nullptr || mButtonsByTag[ButtonIndex_01] == nullptr ||
        mButtonsByTag[ButtonIndex_02] == nullptr || mButtonsByTag[ButtonIndex_03] == nullptr)
        return;

    mButtonsByTag[ButtonIndex_03]->SetActive(false);
    mButtonsByTag[ButtonIndex_02]->SetActive(false);
    mButtonsByTag[ButtonIndex_01]->SetActive(true);
    mButtonsByTag[ButtonIndex_01]->PlayDisableAnim(cannot_carry || use_prohibited);
    mButtonsByTag[ButtonIndex_00]->SetActive(true);
    mButtonsByTag[ButtonIndex_00]->PlayDisableAnim(false);
}

// NON_MATCHING: codegen only; the negation of the "item has the use tag" test is applied
// separately in each branch of the test instead of once to the merged result, which changes the
// layout of that block. The same flag value is computed.
void ScreenSystemWindow00::updateInventoryFoodCommandButtons(const sead::SafeString& name) {
    al::ByamlIter iter;
    ksys::act::InfoData::instance()->getActorIter(&iter, name.cstr(), true);

    // Whether the player is not in a rune state. False if there is no player.
    bool not_using_rune = false;
    auto* player_info = act::PlayerInfo::instance();
    if (player_info != nullptr) {
        if (auto* player = player_info->getPlayer())
            not_using_rune = !player->isUsingRuneMaybe();
    }

    mTypeAnimator->Stop(6.0f);

    auto* pouch_mgr = PauseMenuDataMgr::instance();
    const bool nothing_grabbed = pouch_mgr->isNothingBeingGrabbed();

    bool cannot_use = true;
    if (not_using_rune && nothing_grabbed)
        cannot_use = !(iter.isValid() && ksys::act::InfoData::instance()->hasTag(iter, 0x14185415));

    const bool has_eat_tag =
        iter.isValid() && ksys::act::InfoData::instance()->hasTag(iter, 0xdac84a6c);
    mDecideButtonIndex = 0x5d;
    mCancelButtonIndex = 0x5b;

    const bool use_prohibited = has_eat_tag ? ksys::gdt::getFlag_EatProhibition(false) :
                                              ksys::gdt::getFlag_UseProhibition(false);

    eui::MessageString msg;
    if (iter.isValid() && ksys::act::InfoData::instance()->hasTag(iter, 0xd75da434)) {
        getMessage(sMessageSet, "0040", msg);
        mCommandType = 6;
    } else if (has_eat_tag) {
        getMessage(sMessageSet, "0032", msg);
        mCommandType = 5;
    } else {
        getMessage(sMessageSet, "0024", msg);
        mCommandType = 4;
    }

    sead::FixedSafeString<6> text_id("0034");
    sead::FixedSafeString<6> button_id("0004");
    if (mButton02Layout != nullptr)
        setWidgetString_0(mButton02Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, text_id, msg);
    if (mButton01Layout != nullptr)
        setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, button_id, msg);
    if (mButton00Layout != nullptr)
        setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

    if (mButtonsByTag[ButtonIndex_00] == nullptr || mButtonsByTag[ButtonIndex_01] == nullptr ||
        mButtonsByTag[ButtonIndex_02] == nullptr || mButtonsByTag[ButtonIndex_03] == nullptr)
        return;

    mButtonsByTag[ButtonIndex_03]->SetActive(false);
    mButtonsByTag[ButtonIndex_02]->SetActive(true);
    mButtonsByTag[ButtonIndex_02]->PlayDisableAnim(cannot_use || use_prohibited);
    mButtonsByTag[ButtonIndex_01]->SetActive(true);
    mButtonsByTag[ButtonIndex_01]->PlayDisableAnim(false);
    mButtonsByTag[ButtonIndex_00]->SetActive(true);
    mButtonsByTag[ButtonIndex_00]->PlayDisableAnim(false);
}

void ScreenSystemWindow00::updateInventoryOtherItemCommandButtons(const sead::SafeString& name) {
    al::ByamlIter iter;
    ksys::act::InfoData::instance()->getActorIter(&iter, name.cstr(), true);

    // Whether the player is in a rune state. True if there is no player.
    bool using_rune = true;
    auto* player_info = act::PlayerInfo::instance();
    if (player_info != nullptr) {
        if (auto* player = player_info->getPlayer())
            using_rune = player->isUsingRuneMaybe();
    }

    mTypeAnimator->Stop(5.0f);

    auto* pouch_mgr = PauseMenuDataMgr::instance();
    const bool nothing_grabbed = pouch_mgr->isNothingBeingGrabbed();

    bool cannot_carry = true;
    if (!using_rune && nothing_grabbed) {
        if (iter.isValid())
            cannot_carry = !ksys::act::InfoData::instance()->hasTag(iter, 0x14185415);
    }

    const bool has_eat_tag =
        iter.isValid() && ksys::act::InfoData::instance()->hasTag(iter, 0xdac84a6c);
    mDecideButtonIndex = 0x5c;
    mCancelButtonIndex = 0x5b;

    const bool use_prohibited = has_eat_tag ? ksys::gdt::getFlag_EatProhibition(false) :
                                              ksys::gdt::getFlag_UseProhibition(false);

    eui::MessageString msg;
    if (iter.isValid() && ksys::act::InfoData::instance()->hasTag(iter, 0xd75da434)) {
        getMessage(sMessageSet, "0040", msg);
        mCommandType = 6;
    } else if (has_eat_tag) {
        getMessage(sMessageSet, "0032", msg);
        mCommandType = 5;
    } else {
        getMessage(sMessageSet, "0024", msg);
        mCommandType = 4;
    }

    sead::FixedSafeString<6> button_id("0004");
    if (mButton01Layout != nullptr)
        setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, button_id, msg);
    if (mButton00Layout != nullptr)
        setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

    if (mButtonsByTag[ButtonIndex_00] == nullptr || mButtonsByTag[ButtonIndex_01] == nullptr ||
        mButtonsByTag[ButtonIndex_02] == nullptr || mButtonsByTag[ButtonIndex_03] == nullptr)
        return;

    mButtonsByTag[ButtonIndex_03]->SetActive(false);
    mButtonsByTag[ButtonIndex_02]->SetActive(false);
    mButtonsByTag[ButtonIndex_01]->SetActive(true);
    mButtonsByTag[ButtonIndex_01]->PlayDisableAnim(cannot_carry || use_prohibited);
    mButtonsByTag[ButtonIndex_00]->SetActive(true);
    mButtonsByTag[ButtonIndex_00]->PlayDisableAnim(false);
}

// NON_MATCHING: codegen only. The same calls are made with the same arguments in the same order,
// but the compiler keeps the flags in different registers and branches on the already-computed
// weapon-block flag instead of combining all of the operands without branching; that also costs
// one extra instruction.
void ScreenSystemWindow00::updateInventoryEquippedItemCommandButtons(const sead::SafeString& name) {
    al::ByamlIter iter;
    auto* info_data = ksys::act::InfoData::instance();
    info_data->getActorIter(&iter, name.cstr(), true);
    const PouchItemType item_type = PauseMenuDataMgr::getType(name, &iter);

    // Whether the player is in a state that allows equipment changes. False if there is no player.
    bool equip_change_allowed = false;
    // Whether the player's state blocks the weapon commands. True if there is no player.
    bool weapon_commands_blocked = true;
    auto* player_info = act::PlayerInfo::instance();
    if (player_info != nullptr) {
        if (auto* player = player_info->getPlayer()) {
            equip_change_allowed = !player->isEquipChangeBlocked();
            weapon_commands_blocked =
                isPouchItemWeapon(item_type) && (player->mPlayerFlags5 & 0x4) != 0;
        }
    }

    if (mButtonsByTag[ButtonIndex_L00] != nullptr && mButtonsByTag[ButtonIndex_R00] != nullptr &&
        mButtonsByTag[ButtonIndex_C00] != nullptr) {
        mButtonsByTag[ButtonIndex_L00]->SetActive(false);
        mButtonsByTag[ButtonIndex_R00]->SetActive(false);
        mButtonsByTag[ButtonIndex_C00]->SetActive(false);
    }

    if (iter.isValid() && info_data->hasTag(iter, 0x9723a5b4)) {
        // The item cannot be equipped, so only the "do nothing" and cancel commands are shown.
        mTypeAnimator->Stop(5.0f);
        mDecideButtonIndex = 0x5c;
        mCancelButtonIndex = 0x5b;

        const bool change_equip_prohibited = ksys::gdt::getFlag_ChangeEquipProhibition(false);

        eui::MessageString msg;
        sead::FixedSafeString<6> text_id("0049");
        sead::FixedSafeString<6> button_id("0004");
        getMessage(sMessageSet, text_id, msg);
        if (mButton01Layout != nullptr)
            setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
        getMessage(sMessageSet, button_id, msg);
        if (mButton00Layout != nullptr)
            setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

        if (mButtonsByTag[ButtonIndex_00] == nullptr || mButtonsByTag[ButtonIndex_01] == nullptr ||
            mButtonsByTag[ButtonIndex_02] == nullptr || mButtonsByTag[ButtonIndex_03] == nullptr)
            return;

        mButtonsByTag[ButtonIndex_03]->SetActive(false);
        mButtonsByTag[ButtonIndex_02]->SetActive(false);
        mButtonsByTag[ButtonIndex_01]->SetActive(true);
        mButtonsByTag[ButtonIndex_01]->PlayDisableAnim(weapon_commands_blocked ||
                                                       change_equip_prohibited);
        mButtonsByTag[ButtonIndex_00]->SetActive(true);
        mButtonsByTag[ButtonIndex_00]->PlayDisableAnim(false);
        return;
    }

    if (item_type > PouchItemType::Shield || item_type == PouchItemType::Arrow) {
        // Items that cannot be equipped only have two commands.
        mTypeAnimator->Stop(5.0f);
        mDecideButtonIndex = 0x5c;
        mCancelButtonIndex = 0x5b;

        const bool change_equip_prohibited = ksys::gdt::getFlag_ChangeEquipProhibition(false);

        eui::MessageString msg;
        sead::FixedSafeString<6> text_id("0028");
        sead::FixedSafeString<6> button_id("0004");
        getMessage(sMessageSet, text_id, msg);
        if (mButton01Layout != nullptr)
            setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
        getMessage(sMessageSet, button_id, msg);
        if (mButton00Layout != nullptr)
            setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

        if (mButtonsByTag[ButtonIndex_00] == nullptr || mButtonsByTag[ButtonIndex_01] == nullptr ||
            mButtonsByTag[ButtonIndex_02] == nullptr || mButtonsByTag[ButtonIndex_03] == nullptr)
            return;

        mButtonsByTag[ButtonIndex_03]->SetActive(false);
        mButtonsByTag[ButtonIndex_02]->SetActive(false);
        mButtonsByTag[ButtonIndex_01]->SetActive(true);
        mButtonsByTag[ButtonIndex_01]->PlayDisableAnim(weapon_commands_blocked ||
                                                       change_equip_prohibited);
        mButtonsByTag[ButtonIndex_00]->SetActive(true);
        mButtonsByTag[ButtonIndex_00]->PlayDisableAnim(false);
        return;
    }

    // Weapons that can be equipped get an additional command.
    mTypeAnimator->Stop(6.0f);
    mDecideButtonIndex = 0x5d;
    mCancelButtonIndex = 0x5b;

    bool change_equip_prohibited = ksys::gdt::getFlag_ChangeEquipProhibition(false);
    bool trash_prohibited = ksys::gdt::getFlag_TrashProhibition(false) || isOpenedMessageGet();
    const bool cannot_be_dropped = iter.isValid() && info_data->hasTag(iter, 0x4850af43);

    if (isPlayerWeaponOneHitObliterator()) {
        if (name == "Weapon_Sword_502") {
            change_equip_prohibited = true;
            trash_prohibited = true;
        } else if (item_type == PouchItemType::Sword) {
            change_equip_prohibited = true;
        }
    }

    eui::MessageString msg;
    sead::FixedSafeString<6> text_id("0028");
    sead::FixedSafeString<6> button1_id("0029");
    sead::FixedSafeString<6> button2_id("0004");
    getMessage(sMessageSet, text_id, msg);
    if (mButton02Layout != nullptr)
        setWidgetString_0(mButton02Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, button1_id, msg);
    if (mButton01Layout != nullptr)
        setWidgetString_0(mButton01Layout, "T_Btn_00", msg);
    getMessage(sMessageSet, button2_id, msg);
    if (mButton00Layout != nullptr)
        setWidgetString_0(mButton00Layout, "T_Btn_00", msg);

    if (mButtonsByTag[ButtonIndex_00] == nullptr || mButtonsByTag[ButtonIndex_01] == nullptr ||
        mButtonsByTag[ButtonIndex_02] == nullptr || mButtonsByTag[ButtonIndex_03] == nullptr)
        return;

    mButtonsByTag[ButtonIndex_03]->SetActive(false);
    mButtonsByTag[ButtonIndex_02]->SetActive(true);
    mButtonsByTag[ButtonIndex_02]->PlayDisableAnim(weapon_commands_blocked ||
                                                   change_equip_prohibited);
    mButtonsByTag[ButtonIndex_01]->SetActive(true);
    mButtonsByTag[ButtonIndex_01]->PlayDisableAnim(weapon_commands_blocked || cannot_be_dropped ||
                                                   trash_prohibited || !equip_change_allowed);
    mButtonsByTag[ButtonIndex_00]->SetActive(true);
    mButtonsByTag[ButtonIndex_00]->PlayDisableAnim(false);
}

void ScreenSystemWindow00::updateInventoryFlashbackItemCommandButtons() {
    sead::FixedSafeString<64> text_id("0054");
    sead::FixedSafeString<64> button_id("0004");

    eui::MessageString text;
    eui::MessageString button;
    getMessage(sMessageSet, text_id, text);
    getMessage(sMessageSet, button_id, button);

    mDecideButtonIndex = 0x5c;
    mCancelButtonIndex = 0x5b;
    mTypeAnimator->Stop(8.0f);

    if (mButton01Layout != nullptr && mButton00Layout != nullptr) {
        setWidgetString_0(mButton01Layout, "T_Btn_00", text);
        setWidgetString_0(mButton00Layout, "T_Btn_00", button);
    }

    const bool flashback_demo_prohibited = ksys::gdt::getFlag_PlayFlashbackDemoProhibition(false);

    if (mButtonsByTag[ButtonIndex_L00] != nullptr && mButtonsByTag[ButtonIndex_R00] != nullptr &&
        mButtonsByTag[ButtonIndex_C00] != nullptr) {
        mButtonsByTag[ButtonIndex_L00]->SetActive(false);
        mButtonsByTag[ButtonIndex_R00]->SetActive(false);
        mButtonsByTag[ButtonIndex_C00]->SetActive(false);
        mButtonsByTag[ButtonIndex_03]->SetActive(false);
        mButtonsByTag[ButtonIndex_02]->SetActive(false);
        mButtonsByTag[ButtonIndex_01]->SetActive(true);
        mButtonsByTag[ButtonIndex_01]->PlayDisableAnim(flashback_demo_prohibited);
        mButtonsByTag[ButtonIndex_00]->SetActive(true);
        mButtonsByTag[ButtonIndex_00]->PlayDisableAnim(false);
    }
}

bool ScreenSystemWindow00::isEnableControl() const {
    return true;
}

void ScreenSystemWindow00::requestOpen() {}

void ScreenSystemWindow00::requestClose() {}

}  // namespace uking::ui
