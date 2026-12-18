#include "Game/UI/uiPaPauseSavePart.h"

#include <prim/seadSafeString.h>

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/System/actMotorcycleMgr.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"

namespace uking::ui {

/// The plus/minus button guide variants. The first is shown when only one of the two buttons is
/// available, the second when both are.
const ButtonGuide sPlusMinusGuides[] = {{10, sead::SafeString("0019")},
                                        {11, sead::SafeString("0020")}};
/// The cross key guide variants, one per number of available cross directions.
const ButtonGuide sCrossKeyGuides[] = {
    {14, sead::SafeString("0022")}, {16, sead::SafeString("0021")}, {13, sead::SafeString("0023")}};

GuideTable sPlusMinusGuide = {2, sPlusMinusGuides};
GuideTable sCrossKeyGuide = {3, sCrossKeyGuides};

PaPauseSavePart::PaPauseSavePart(eui::LayoutEx* owner) : PartBase(owner) {}

PaPauseSavePart::~PaPauseSavePart() {}

void PaPauseSavePart::cacheSystemTabButtons() {
    mSystemTabButtons[0] = findButtonByTag(0x4d);
    mSystemTabButtons[1] = findButtonByTag(0x4e);
    mSystemTabButtons[2] = findButtonByTag(0x4f);
    mSystemTabButtons[3] = findButtonByTag(0x50);
    mSystemTabButtons[4] = findButtonByTag(0x51);
    mSystemTabButtons[5] = findButtonByTag(0x52);

    if (mSystemTabButtons[3]) {
        mNewAnim = mSystemTabButtons[3]->getLayout()->createAnimatorAuto("New", false);
        if (mNewAnim)
            mNewAnim->StopAtMin();
    }

    if (mSystemTabButtons[4]) {
        mDlcBtnAnim = mLayout->createAnimatorAuto("DLCbtn", true);
        if (mDlcBtnAnim)
            mDlcBtnAnim->StopAtMax();
    }
}

bool PaPauseSavePart::setActive(bool active) {
    if (active) {
        if (mMessageTransceiver.getState()->getId() !=
            static_cast<ksys::frm::StateBase*>(&ksys::ui::sStateInit)->getId())
            return false;
        mMessageTransceiver.changeState(&sStateWait);
    } else {
        mMessageTransceiver.changeState(&ksys::ui::sStateInit);
    }
    return true;
}

bool PaPauseSavePart::isBusy() {
    if (mMessageTransceiver.getState()->getId() ==
        static_cast<ksys::frm::StateBase*>(&ksys::ui::sStateInit)->getId())
        return false;
    return mMessageTransceiver.getState()->getId() !=
           static_cast<ksys::frm::StateBase*>(&sStateWait)->getId();
}

void PaPauseSavePart::init() {
    mLayoutAllTips = mLayout->findPartsLayout("Pa_AllTips_00");
    if (mLayoutAllTips) {
        mTypeAnim = mLayoutAllTips->tryCreateAnimatorAuto("Type", true);
        if (mTypeAnim)
            mTypeAnim->StopAtMin();

        mOpenLAnim = mLayoutAllTips->tryCreateAnimatorAuto("OpenL", true);
        mOpenZRAnim = mLayoutAllTips->tryCreateAnimatorAuto("OpenZR", true);
        mOpenRAnim = mLayoutAllTips->tryCreateAnimatorAuto("OpenR", true);
        mOpenYAnim = mLayoutAllTips->tryCreateAnimatorAuto("OpenY", true);
        mOpenPlusMinusAnim = mLayoutAllTips->tryCreateAnimatorAuto("OpenPlusMinus", true);
        mOpenCrossKeyAnim = mLayoutAllTips->tryCreateAnimatorAuto("OpenCrossKey", true);
        mOpenRStickPressAnim = mLayoutAllTips->tryCreateAnimatorAuto("OpenRStickPress", true);
        mOptionAnim = mLayoutAllTips->tryCreateAnimatorAuto("Option", true);
    }

    mMessageTransceiver.setInitialState(&ksys::ui::sStateInit);
}

void PaPauseSavePart::update() {
    mAddOnContentShop.update();
    mMessageTransceiver.run();
}

// NON_MATCHING: codegen only. The compiler allocates the guide availability flags, the on-foot
// state and the temporary strings to different registers, materialises the button guide table
// addresses with an extra load and schedules a few flag tests differently; the calls, the branches
// and the resulting values are the same as the original, and the function is within a few percent
// of the original size.
void PaPauseSavePart::onScreenOpenStart() {
    act::Player* player = getPlayerActor(nullptr);

    bool on_foot;
    if (!player) {
        on_foot = true;
    } else if (player->isRidingHorse()) {
        if (mTypeAnim)
            mTypeAnim->Stop(1.0f);
        on_foot = false;
    } else if (player->mStateFlags & (1u << 17)) {
        // The player is on a mount that is not a horse.
        if (mTypeAnim)
            mTypeAnim->Stop(2.0f);
        on_foot = false;
    } else {
        if (mTypeAnim)
            mTypeAnim->Stop(0.0f);
        on_foot = true;
    }

    {
        const bool flag = getControlGuideFlag(0x16);
        if (mOpenLAnim) {
            if (flag)
                mOpenLAnim->StopAtMax();
            else
                mOpenLAnim->StopAtMin();
        }
    }
    {
        const bool flag = getControlGuideFlag(7);
        if (mOpenZRAnim) {
            if (flag)
                mOpenZRAnim->StopAtMax();
            else
                mOpenZRAnim->StopAtMin();
        }
    }
    {
        bool flag = getRuntimeTipFlag(9);
        if (!flag)
            flag = getControlGuideFlag(0x1c);
        if (mOpenRAnim) {
            if (flag)
                mOpenRAnim->StopAtMax();
            else
                mOpenRAnim->StopAtMin();
        }
    }
    {
        const bool flag = getControlGuideFlag(4);
        if (mOpenYAnim) {
            if (flag)
                mOpenYAnim->StopAtMax();
            else
                mOpenYAnim->StopAtMin();
        }
    }

    const bool plus_minus_a = getControlGuideFlag(5);
    const bool plus_minus_b = getControlGuideFlag(0x11);
    if (mOpenPlusMinusAnim)
        mOpenPlusMinusAnim->Stop(
            static_cast<f32>(static_cast<s32>(plus_minus_b) + static_cast<s32>(plus_minus_a)));

    {
        sead::FixedSafeString<64> name;
        s32 index = 0;

        if (plus_minus_a) {
            name.format("T_IconPlusMinus_%02d", 0);
            setButtonIconGlyphText(mLayoutAllTips, name, sPlusMinusGuide.guides[0].frame);

            eui::MessageString message;
            getMessage("LayoutMsg/PauseMenu_00", sPlusMinusGuide.guides[0].message, message);

            name.format("T_PlusMinus_%02d", 0);
            setWidgetString_0(mLayoutAllTips, name, message);
            index = 1;
        }

        if (plus_minus_b) {
            const ButtonGuide& guide =
                sPlusMinusGuide.count > 1 ? sPlusMinusGuide.guides[1] : sPlusMinusGuide.guides[0];

            name.format("T_IconPlusMinus_%02d", index);
            setButtonIconGlyphText(mLayoutAllTips, name, guide.frame);

            eui::MessageString message;
            getMessage("LayoutMsg/PauseMenu_00", guide.message, message);

            name.format("T_PlusMinus_%02d", index);
            setWidgetString_0(mLayoutAllTips, name, message);
        }
    }

    const bool cross_key_a = getControlGuideFlag(0x1b);
    bool cross_key_b = getControlGuideFlag(0x17);
    if (!cross_key_b)
        cross_key_b = getControlGuideFlag(0x18);
    if (!cross_key_b)
        cross_key_b = getControlGuideFlag(0x19);
    if (!cross_key_b)
        cross_key_b = getControlGuideFlag(0x1a);
    const bool cross_key_c = on_foot && getControlGuideFlag(0x14);

    if (mOpenCrossKeyAnim)
        mOpenCrossKeyAnim->Stop(static_cast<f32>(static_cast<s32>(cross_key_a) +
                                                 static_cast<s32>(cross_key_b) +
                                                 static_cast<s32>(cross_key_c)));

    {
        sead::FixedSafeString<64> name;
        s32 index = 0;

        if (cross_key_a) {
            name.format("T_IconCrossKey_%02d", 0);
            setButtonIconGlyphText(mLayoutAllTips, name, sCrossKeyGuide.guides[0].frame);

            eui::MessageString message;
            getMessage("LayoutMsg/PauseMenu_00", sCrossKeyGuide.guides[0].message, message);

            name.format("T_CrossKey_%02d", 0);
            setWidgetString_0(mLayoutAllTips, name, message);
            index = 1;
        }

        if (cross_key_b) {
            const ButtonGuide& guide =
                sCrossKeyGuide.count > 1 ? sCrossKeyGuide.guides[1] : sCrossKeyGuide.guides[0];

            name.format("T_IconCrossKey_%02d", index);
            setButtonIconGlyphText(mLayoutAllTips, name, guide.frame);

            eui::MessageString message;
            getMessage("LayoutMsg/PauseMenu_00", guide.message, message);

            name.format("T_CrossKey_%02d", index);
            setWidgetString_0(mLayoutAllTips, name, message);
            ++index;
        }

        if (cross_key_c) {
            const ButtonGuide& guide =
                sCrossKeyGuide.count > 2 ? sCrossKeyGuide.guides[2] : sCrossKeyGuide.guides[0];

            name.format("T_IconCrossKey_%02d", index);
            setButtonIconGlyphText(mLayoutAllTips, name, guide.frame);

            eui::MessageString message;
            getMessage("LayoutMsg/PauseMenu_00", guide.message, message);

            name.format("T_CrossKey_%02d", index);
            setWidgetString_0(mLayoutAllTips, name, message);
        }
    }

    {
        const bool flag = getControlGuideFlag(0xa);
        if (mOpenRStickPressAnim) {
            if (flag)
                mOpenRStickPressAnim->StopAtMax();
            else
                mOpenRStickPressAnim->StopAtMin();
        }
    }
    {
        const bool flag = ksys::gdt::getFlag_JumpButtonChange(false);
        if (mOptionAnim) {
            if (flag)
                mOptionAnim->StopAtMax();
            else
                mOptionAnim->StopAtMin();
        }
    }
    {
        const bool flag = Manager::instance()->hasControllerTipEntriesMaybe();
        if (mNewAnim) {
            if (flag)
                mNewAnim->StopAtMax();
            else
                mNewAnim->StopAtMin();
        }
    }

    if (mTypeAnim && mTypeAnim->mFrame == 1.0f) {
        MotorcycleMgr* moto = MotorcycleMgr::instance();
        if (moto && moto->checkIsActorRidingMotorcycle(player)) {
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0205", message);
                setWidgetString_0(mLayoutAllTips, "T_R_01", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0206", message);
                setWidgetString_0(mLayoutAllTips, "T_Lstick_02", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0207", message);
                setWidgetString_0(mLayoutAllTips, "T_Lstick_03", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0208", message);
                setWidgetString_0(mLayoutAllTips, "T_Lstick_06", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0209", message);
                setWidgetString_0(mLayoutAllTips, "T_A_01", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0210", message);
                setWidgetString_0(mLayoutAllTips, "T_B_01", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "Pa_Save_00-Pa_AllTips_00-T_X_01", message);
                setWidgetString_0(mLayoutAllTips, "T_X_01", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0211", message);
                setWidgetString_0(mLayoutAllTips, "T_ControlTitle_01", message);
            }
        } else {
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0212", message);
                setWidgetString_0(mLayoutAllTips, "T_R_01", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0213", message);
                setWidgetString_0(mLayoutAllTips, "T_Lstick_02", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0214", message);
                setWidgetString_0(mLayoutAllTips, "T_Lstick_03", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0215", message);
                setWidgetString_0(mLayoutAllTips, "T_Lstick_06", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0216", message);
                setWidgetString_0(mLayoutAllTips, "T_A_01", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0217", message);
                setWidgetString_0(mLayoutAllTips, "T_B_01", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "Pa_Save_00-Pa_AllTips_00-T_X_01", message);
                setWidgetString_0(mLayoutAllTips, "T_X_01", message);
            }
            {
                eui::MessageString message;
                getMessage("LayoutMsg/PauseMenu_00", "0218", message);
                setWidgetString_0(mLayoutAllTips, "T_ControlTitle_01", message);
            }
        }
    }

    updateSystemTabButtonsEnabled(this);
    mEventTriggered = false;
}

void PaPauseSavePart::onScreenButtonOnStart(eui::AnimButton* button) {}

void PaPauseSavePart::onScreenButtonOffStart() {}

}  // namespace uking::ui
