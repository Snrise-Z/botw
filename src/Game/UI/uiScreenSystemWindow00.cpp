#include "Game/UI/uiScreenSystemWindow00.h"

#include <nn/ui2d/ui2d_Pane.h>

#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiScreen.h"

namespace uking::ui {

namespace {

/// The message set that the window's button and text messages are looked up in.
const sead::SafeString sMessageSet("LayoutMsg/SystemWindow_00");

}  // namespace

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

    mButtonC00->PlayDisableAnim(false);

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

}  // namespace uking::ui
