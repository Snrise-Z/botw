#include "Game/UI/uiPaShopItemNamePart.h"

#include <prim/seadSafeString.h>

#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiTraceGaugeControl.h"
#include "KingSystem/System/UI/ui2dAnimTransform.h"

namespace uking::ui {

PaShopItemNamePart::PaShopItemNamePart(eui::LayoutEx* owner) : PartBase(owner) {}

PaShopItemNamePart::~PaShopItemNamePart() = default;

void PaShopItemNamePart::init(sead::Heap* heap) {
    mEquipAnimator = mLayout->createAnimatorAuto("Equip", true);
    if (mEquipAnimator)
        mEquipAnimator->StopAtMin();

    mItemParamNumAnimator = mLayout->createAnimatorAuto("ItemParamNum", true);
    if (mItemParamNumAnimator)
        mItemParamNumAnimator->StopAtMin();

    mParamNumPart.initAnimators(mLayout->findPartsLayout("Pa_ParamNum_00"));
    mSpIconNumPart.init(mLayout->findPartsLayout("Pa_ParamSp_00"));
    mSpIconListPart.init(mLayout->findPartsLayout("Pa_ParamCookSp_00"), heap);
    mSpIconListPart.setAlignPane(findAlignPaneByNameMaybe(mLayout, "N_Align_01"));
}

void PaShopItemNamePart::setParamHeartPart(eui::TraceGaugeControl* control) {
    mHeartPart = control;
    if (control)
        control->setTracingEnabled(false);
}

void PaShopItemNamePart::setItemName(const sead::SafeString& name) {
    eui::MessageString message;
    getItemNameMessage(name, message);
    setWidgetString_0(mLayout, "T_ItemName_00", message);
    setWidgetString(mLayout, "T_CookName_00", sead::SafeString::cEmptyString);
}

void PaShopItemNamePart::setCookName(const sead::SafeString& name) {
    eui::MessageString message;
    getItemNameMessage(name, message);
    setWidgetString_0(mLayout, "T_CookName_00", message);
    setWidgetString(mLayout, "T_ItemName_00", sead::SafeString::cEmptyString);
}

void PaShopItemNamePart::setWeaponParams(const sead::SafeString& name) {
    if (mEquipAnimator && mEquipAnimator->mFrame != 0.0f)
        mEquipAnimator->StopAtMin();

    mSpIconNumPart.hideMaybe();

    if (mItemParamNumAnimator)
        mItemParamNumAnimator->Stop(1.0f);

    PauseMenuDataMgr* mgr = PauseMenuDataMgr::instance();
    PouchItemType type = PauseMenuDataMgr::getType(name, nullptr);
    const PouchItem* equipped = mgr->getEquippedItem(type);
    s32 power = getItemAttackOrGuardPower(name, type == PouchItemType::Shield);

    s32 value;
    s32 bow_add_value;
    if (type == PouchItemType::Bow) {
        bow_add_value = getBowActorInfoAddValue(name);
        value = 1;
    } else {
        bow_add_value = 0;
        value = type == PouchItemType::Shield ? 2 : 0;
    }

    s32 old_power = 0;
    s32 old_bow_add_value = 0;
    if (equipped) {
        WeaponStats stats;
        getWeaponStats(*equipped, &stats);
        old_power = stats.power;
        old_bow_add_value = stats.bow_add_value;
    }

    mParamNumPart.setCompareValues(value, old_power, power, old_bow_add_value, bow_add_value);
}

// NON_MATCHING: the compiler hoists the current animation frame load above the flag test and
// shares it between the two branches; the original loads it separately in each branch.
void PaShopItemNamePart::setArmorParams(const sead::SafeString& name,
                                        const sead::SafeString& old_name, bool flag) {
    if (mEquipAnimator) {
        if (flag) {
            if (mEquipAnimator->mFrame != static_cast<f32>(mEquipAnimator->GetFrameSize()))
                mEquipAnimator->StopAtMax();
        } else {
            if (mEquipAnimator->mFrame != 0.0f)
                mEquipAnimator->StopAtMin();
        }
    }

    if (mItemParamNumAnimator)
        mItemParamNumAnimator->Stop(2.0f);

    PouchItemType type = PauseMenuDataMgr::getType(name, nullptr);
    s32 value = type == PouchItemType::ArmorLower ? 5 : 3;
    if (type == PouchItemType::ArmorUpper)
        value = 4;

    ArmorInfo info;
    getArmorInfo(name, &info);

    if (flag) {
        mSpIconNumPart.setArmorBonus(info, true);
        mParamNumPart.setValue(value, info.defence, 0);
    } else {
        ArmorInfo old_info;
        if (!old_name.isEmpty())
            getArmorInfo(old_name, &old_info);
        mSpIconNumPart.setArmorBonus(info, false);
        mParamNumPart.setCompareValues(value, old_info.defence, info.defence, 0, 0);
    }
}

// NON_MATCHING: the compiler hoists the current animation frame load above the flag test and
// shares it between the two branches; the original loads it separately in each branch.
void PaShopItemNamePart::setArmorUpgradeParams(const sead::SafeString& name,
                                               const sead::SafeString& old_name, bool flag_a,
                                               bool flag_b) {
    if (mEquipAnimator) {
        if (flag_a) {
            if (mEquipAnimator->mFrame != static_cast<f32>(mEquipAnimator->GetFrameSize()))
                mEquipAnimator->StopAtMax();
        } else if (mEquipAnimator->mFrame != 0.0f) {
            mEquipAnimator->StopAtMin();
        }
    }

    if (mItemParamNumAnimator)
        mItemParamNumAnimator->Stop(2.0f);

    PouchItemType type = PauseMenuDataMgr::getType(name, nullptr);
    s32 value = type == PouchItemType::ArmorLower ? 5 : 3;
    if (type == PouchItemType::ArmorUpper)
        value = 4;

    ArmorInfo info;
    getArmorInfo(name, &info);
    mSpIconNumPart.setArmorBonus(info, true);

    if (flag_b) {
        ArmorInfo old_info;
        s32 old_defence = 0;
        if (!old_name.isEmpty()) {
            getArmorInfo(old_name, &old_info);
            old_defence = old_info.defence;
        }
        mParamNumPart.setCompareValues(value, old_defence, info.defence, 0, 0);
    } else {
        mParamNumPart.setValue(value, info.defence, 0);
    }
}

// NON_MATCHING: the compiler hoists the item parameter animator load above the recovery test and
// shares it between the two branches; the original loads it separately in each branch.
bool PaShopItemNamePart::setHeartRecoverParams(const sead::SafeString& name) {
    if (mEquipAnimator && mEquipAnimator->mFrame != 0.0f)
        mEquipAnimator->StopAtMin();

    ksys::act::InfoData* info = ksys::act::InfoData::instance();
    s32 recover = 0;
    if (info && info->hasTag(name.cstr(), ksys::act::tags::CanUse))
        recover = getItemHitPointRecover(name);

    bool result = false;
    if (recover != 0) {
        if (mItemParamNumAnimator)
            mItemParamNumAnimator->Stop(3.0f);
        if (mHeartPart) {
            f32 percent = 0.0f;
            calcGaugePercent(static_cast<f32>(recover), 120.0f, &percent);
            mHeartPart->setGaugeValue(percent);
            mHeartPart->setTracingValue(percent);
        }
        result = true;
    } else {
        if (mItemParamNumAnimator)
            mItemParamNumAnimator->Stop(0.0f);
    }

    requestPartLayoutClose(&mSpIconListPart);
    return result;
}

void PaShopItemNamePart::setFoodParams(const CookEffectDisplayInfo& info) {
    if (mEquipAnimator && mEquipAnimator->mFrame != 0.0f)
        mEquipAnimator->StopAtMin();

    if (mItemParamNumAnimator)
        mItemParamNumAnimator->Stop(3.0f);

    if (mHeartPart) {
        const s32 value = info.value;
        f32 percent = 0.0f;
        calcGaugePercent(static_cast<f32>(value), 120.0f, &percent);
        mHeartPart->setGaugeValue(percent);
        mHeartPart->setTracingValue(percent);
    }

    setCookEffectInfoPart(&mSpIconListPart, info);
}

void PaShopItemNamePart::resetParamDisplay() {
    if (mEquipAnimator && mEquipAnimator->mFrame != 0.0f)
        mEquipAnimator->StopAtMin();

    if (mItemParamNumAnimator)
        mItemParamNumAnimator->Stop(0.0f);
}

}  // namespace uking::ui
