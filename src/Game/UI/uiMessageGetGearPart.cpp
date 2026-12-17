#include "Game/UI/uiMessageGetGearPart.h"

#include <math/seadMathCalcCommon.h>

#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiLetterAnimControl.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiTraceGaugeControl.h"

namespace uking::ui {

MessageGetGearPart::MessageGetGearPart(eui::LayoutEx* owner) : PartBase(owner) {}

MessageGetGearPart::~MessageGetGearPart() = default;

void MessageGetGearPart::init(sead::Heap* heap) {
    mParamNumAnim = mLayout->createAnimatorAuto("ItemParamNum", false);
    mEquipAnim = mLayout->createAnimatorAuto("Equip", false);
    mVisibleAnim = mLayout->createAnimatorAuto("Visible", false);

    mSpIconNumPart.init(mLayout->findPartsLayout("Pa_Param_01"));
    mSpIconListPart.init(mLayout->findPartsLayout("Pa_ParamCook_00"), heap);
    mSpIconListPart.setAlignPane(findAlignPaneByNameMaybe(mLayout, "N_Align_00"));

    mRecoverTimeLayout = mLayout->findPartsLayout("Pa_ParamKago_00");
    if (mRecoverTimeLayout)
        mRecoverTimeColorAnim = mRecoverTimeLayout->createAnimatorAuto("Color", false);

    mStarNumWidget.setup(mLayout->findPartsLayout("Pa_Star_00"));
}

void MessageGetGearPart::setRecoverGaugeControl(eui::TraceGaugeControl* control) {
    mRecoverGaugeControl = control;
    if (control)
        control->setTracingEnabled(false);
}

void MessageGetGearPart::setItemNameAndDescription(const sead::SafeString& name) {
    {
        eui::MessageString name_message;
        getItemNameMessage(name, name_message);
        setWidgetString_0(mLayout, "T_ItemName_00", name_message);
        setWidgetString(mLayout, "T_CookName_00", sead::SafeString::cEmptyString);
    }

    if (mCaptionControl) {
        eui::MessageString description_message;
        getItemDescriptionMessage(name, description_message);
        mCaptionControl->changeText(description_message, 0);
        mCaptionControl->start();
    }
}

void MessageGetGearPart::setCookNameAndDescription(const sead::SafeString& name) {
    {
        eui::MessageString name_message;
        getItemNameMessage(name, name_message);
        setWidgetString_0(mLayout, "T_CookName_00", name_message);
        setWidgetString(mLayout, "T_ItemName_00", sead::SafeString::cEmptyString);
    }

    if (mCaptionControl) {
        eui::MessageString description_message;
        getItemDescriptionMessage(name, description_message);
        mCaptionControl->changeText(description_message, 0);
        mCaptionControl->start();
    }
}

void MessageGetGearPart::setPouchItemNameAndDescription(const PouchItem& item) {
    const sead::SafeString& name = item.getName();
    {
        eui::MessageString name_message;
        getItemNameMessage(name, name_message);
        setWidgetString_0(mLayout, "T_ItemName_00", name_message);
        setWidgetString(mLayout, "T_CookName_00", sead::SafeString::cEmptyString);
    }

    sead::FixedSafeString<64> icon_actor_name;
    getMasterSwordIconActorName(item, icon_actor_name);

    eui::MessageString description_message;
    if (mCaptionControl) {
        if (getItemDescriptionMessage(icon_actor_name, description_message))
            getItemDescriptionMessage(name, description_message);
        mCaptionControl->changeText(description_message, 0);
        mCaptionControl->start();
    }
}

void MessageGetGearPart::setParamType(u32 type) {
    if (mParamNumAnim)
        mParamNumAnim->Stop(static_cast<f32>(type));

    if (type != 2)
        mStarNumWidget.close();
}

void MessageGetGearPart::setEquipAnim(bool equip) {
    if (!mEquipAnim)
        return;

    if (equip)
        mEquipAnim->StopAtMax();
    else
        mEquipAnim->StopAtMin();
}

void MessageGetGearPart::setParamVisible(bool visible) {
    if (!mVisibleAnim)
        return;

    if (visible) {
        mVisibleAnim->StopAtMin();
    } else {
        mVisibleAnim->StopAtMax();
        if (mParamNumAnim)
            mParamNumAnim->Stop(0.0f);
        mStarNumWidget.close();
    }
}

void MessageGetGearPart::setWeaponStatsFromPouchItem(const PouchItem& item) {
    WeaponStats stats;
    getWeaponStats(item, &stats);
    mSpIconNumPart.setWeaponBonus(stats, item.getType() == PouchItemType::Bow, item.isEquipped());
}

void MessageGetGearPart::setArmorStatsFromPouchItem(const PouchItem& item) {
    ArmorInfo info;
    getArmorInfo(item.getName(), &info);
    mSpIconNumPart.setArmorBonus(info, item.isEquipped());
    mStarNumWidget.set(info.star_num);
}

void MessageGetGearPart::setArmorStatsFromName(const sead::SafeString& name) {
    ArmorInfo info;
    getArmorInfo(name, &info);
    mSpIconNumPart.setArmorBonus(info, false);
    mStarNumWidget.set(info.star_num);
}

void MessageGetGearPart::setHitPointRecover(int hit_point_recover) {
    if (mRecoverGaugeControl) {
        f32 percent = 0.0f;
        calcGaugePercent(static_cast<f32>(hit_point_recover), 120.0f, &percent);
        mRecoverGaugeControl->setGaugeValue(percent);
        mRecoverGaugeControl->setTracingValue(percent);
    }

    requestPartLayoutClose(&mSpIconListPart);
}

void MessageGetGearPart::setMasterSwordRecoverTimeInfoText() {
    if (!mRecoverTimeLayout)
        return;

    const s32 frames = sead::Mathf::ceil(ksys::gdt::getFlag_MasterSwordRecoverTime(false) /
                                         static_cast<f32>(getVfrFrameRateOr30()));
    setWidgetNumberOrTimeString(mRecoverTimeLayout, "T_Time_00", 1, frames, -1);

    eui::MessageString message;
    getMessage("LayoutMsg/PauseMenuInfo_00", "0011", message);
    setWidgetString_0(mRecoverTimeLayout, "T_SubText_00", message);

    if (mRecoverTimeColorAnim)
        mRecoverTimeColorAnim->StopAtMax();
}

void MessageGetGearPart::setAbilityRechargeTimeText(f32 seconds) {
    if (!mRecoverTimeLayout)
        return;

    const s32 frames = sead::Mathf::ceil(seconds / static_cast<f32>(getVfrFrameRateOr30()));
    setWidgetNumberOrTimeString(mRecoverTimeLayout, "T_Time_00", 1, frames, -1);

    eui::MessageString message;
    getMessage("LayoutMsg/PauseMenuInfo_00", "0010", message);
    setWidgetString_0(mRecoverTimeLayout, "T_SubText_00", message);

    if (frames <= 0) {
        if (mRecoverTimeColorAnim)
            mRecoverTimeColorAnim->StopAtMin();
    } else if (mRecoverTimeColorAnim) {
        mRecoverTimeColorAnim->StopAtMax();
    }
}

}  // namespace uking::ui
