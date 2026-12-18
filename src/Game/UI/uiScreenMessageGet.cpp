#include "Game/UI/uiScreenMessageGet.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/UI/uiManager.h"
#include "Game/UI/uiMapAppDataMgr.h"
#include "Game/UI/uiMessageGetGearPart.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiPickUpWinIconResource.h"
#include "Game/UI/uiPickUpWinMaterial.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/System/UI/UI.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiPictureEx.h"
#include "KingSystem/System/UI/euiUIController.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking::ui {

ScreenMessageGet::ScreenMessageGet() = default;

// NON_MATCHING: the original keeps the address of the first NumberPart in a register while this
// build recomputes it before calling the second NumberPart's destructor; both destroy the parts in
// the same order.
ScreenMessageGet::~ScreenMessageGet() {
    delete mIconHandle;
    if (mCheckAnims) {
        delete[] mCheckAnims;
        mCheckAnims = nullptr;
        mCheckAnimCount = 0;
    }
}

const char* ScreenMessageGet::getLayoutName_() const {
    return "MessageGet_00";
}

ksys::ui::TagProcessor* ScreenMessageGet::doCreateTagProcessor_(sead::Heap* heap) {
    return ksys::ui::ScreenBase::doCreateTagProcessor_(heap);
}

bool ScreenMessageGet::isEnableControl() const {
    return true;
}

void ScreenMessageGet::doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) {
    eui::Screen::doDraw_(info);
}

void ScreenMessageGet::onOpenEnd() {
    if (isDungeonClearSealNumInGetDemoMode()) {
        openDungeonClearSealNumScreen();
        return;
    }

    if (isKorokNutsNumInGetDemoMode()) {
        openKorokNutsNumScreen();
        return;
    }

    if (isHeroSealNumInGetDemoMode(0)) {
        openHeroSealNumScreen(0);
        return;
    }
    if (isHeroSealNumInGetDemoMode(1)) {
        openHeroSealNumScreen(1);
        return;
    }
    if (isHeroSealNumInGetDemoMode(2)) {
        openHeroSealNumScreen(2);
        return;
    }
    if (isHeroSealNumInGetDemoMode(3)) {
        openHeroSealNumScreen(3);
        return;
    }

    if (mABtnLayout) {
        mABtnLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);
        mABtnOpen = true;
    }
}

void ScreenMessageGet::onCloseStart() {
    mStatCompareText = sead::SafeString::cEmptyString;
    mCompareValue = -1;
    mCompareMin = 0;
    mCompareMax = 0;
}

void ScreenMessageGet::onCloseEnd() {
    ksys::ui::UI::instance()->getMessage().clear();
    resetGetDemoInvalidOpenPouch();
}

void ScreenMessageGet::onUpdate() {
    if (!mIsHeroSoulOrSeal && mIconHandle->requestedLoad() && mIconHandle->isSuccess() &&
        mIconHandle->getResource()) {
        nn::ui2d::Material* material = mIcon00->GetMaterial();
        sead::DirectResource* resource = mIconHandle->getResource();
        ksys::res::Resource* casted = sead::DynamicCast<ksys::res::Resource>(resource);
        materialTexMap(material)->mTexture =
            &reinterpret_cast<PickUpWinIconResource*>(casted)->mTextureInfo;
        mIcon00->Show();

        material = mIcon01->GetMaterial();
        resource = mIconHandle->getResource();
        casted = sead::DynamicCast<ksys::res::Resource>(resource);
        materialTexMap(material)->mTexture =
            &reinterpret_cast<PickUpWinIconResource*>(casted)->mTextureInfo;
        mIcon01->Show();

        requestCapture_();
        mIsHeroSoulOrSeal = true;
    }

    if (!isOpened())
        return;

    if (!mABtnOpen) {
        if (!isDungeonClearSealNumScreenBusy() && !isKorokNutsNumScreenBusy() && mABtnLayout) {
            mABtnLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);
            mABtnOpen = true;
        }
        return;
    }

    if (!(mFlags & ksys::ui::ScreenBaseEx::Flag_CanCloseByBoxCursor))
        return;
    if (!getActiveControlIfAny(this))
        return;
    if (!mUIController)
        return;
    if (!(mUIController->isTrig(1) || mUIController->isBoxCursorActive_()))
        return;

    Manager* mgr = Manager::instance();
    if (mgr->hasAnyPauseCtrlFlag() && mgr->mMenuType == 1)
        return;

    if (mABtnLayout && mDecideOutAnimator) {
        mABtnLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);
        mDecideOutAnimator->PlayAuto(1.0f);
    }

    close(static_cast<eui::Screen::CloseOption>(-1));
}

// NON_MATCHING: identical logic; the compiler lays the item-type branches out in a different order
// and keeps some values in different places, so the instruction scheduling differs and the function
// is a few bytes shorter.
void ScreenMessageGet::setupGetItemMessageStats(MessageGetGearPart* gear_part,
                                                NumberPart* number_part, const PouchItem* item,
                                                const sead::SafeString& name, PouchItemType type) {
    mItemStatText.clear();
    mCookEffectId = -1;
    mCookEffectLevel = 1;

    if (!gear_part)
        return;

    PauseMenuDataMgr* mgr = PauseMenuDataMgr::instance();
    ksys::act::InfoData* info_data = ksys::act::InfoData::instance();
    if (!mgr || !info_data)
        return;

    const sead::SafeString& item_name = item ? item->getName() : name;

    if (type == PouchItemType::Arrow) {
        gear_part->setParamType(0);
    } else if (static_cast<u32>(type) <= 3) {
        gear_part->setParamType(1);

        const PouchItem* equipped = mgr->getEquippedItem(type);
        s32 mode = 0;
        if (type == PouchItemType::Bow)
            mode = 1;
        else if (type == PouchItemType::Shield)
            mode = 2;

        s32 old_power;
        s32 old_mode = 0;
        s32 new_mode;
        s32 equipped_power = 0;
        if (!item) {
            old_power = getItemAttackOrGuardPower(item_name, type == PouchItemType::Shield);
            if (type == PouchItemType::Bow)
                new_mode = getBowActorInfoAddValue(item_name);
            else
                new_mode = 0;
        } else {
            WeaponStats stats;
            getWeaponStats(*item, &stats);
            old_power = stats.power;
            new_mode = stats.bow_add_value;

            if (equipped && !item->isEquipped()) {
                getWeaponStats(*equipped, &stats);
                equipped_power = stats.power;
                old_mode = stats.bow_add_value;
            }
        }

        if (name == "Weapon_Sword_080" || name == "Weapon_Sword_081") {
            equipped_power = ksys::act::getAttackPower(info_data, item_name.cstr()) +
                             ksys::gdt::getFlag_100enemy_SwordPower_StartTmp(false);
        }

        sead::SafeString equipped_name = equipped ? equipped->getName() : sead::SafeString();

        s32 value = old_power;
        s32 old_number = equipped_power;
        s32 display = 0;
        if (getOneHitObliteratorDisplayLife(name, &display, true)) {
            value = display;
        } else if (getOneHitObliteratorDisplayLife(equipped_name, &display, false)) {
            old_number = display;
        }

        number_part->setCompareValues(static_cast<u32>(mode), old_number, value, old_mode,
                                      new_mode);
        mCompareValue = static_cast<s32>(type);
        mCompareMin = value;
        mCompareMax = new_mode;

        if (item)
            gear_part->setWeaponStatsFromPouchItem(*item);
        else
            gear_part->setWeaponStatsFromName(item_name);
    } else {
        if (isPouchItemArmor(type)) {
            gear_part->setParamType(2);

            s32 mode = 4;
            if (type == PouchItemType::ArmorHead)
                mode = 3;
            else if (type == PouchItemType::ArmorLower)
                mode = 5;

            s32 old_value = 0;
            if (!mStatCompareText.isEmpty()) {
                old_value = ksys::act::getArmorDefenceAddLevel(info_data, mStatCompareText.cstr());
            } else {
                const PouchItem* equipped = mgr->getEquippedItem(type);
                if (equipped)
                    old_value =
                        ksys::act::getArmorDefenceAddLevel(info_data, equipped->getName().cstr());
            }

            s32 new_value = ksys::act::getArmorDefenceAddLevel(info_data, item_name.cstr());
            number_part->setCompareValues(static_cast<u32>(mode), old_value, new_value, 0, 0);
            mCompareValue = static_cast<s32>(type);
            mCompareMin = new_value;

            if (item)
                gear_part->setArmorStatsFromPouchItem(*item);
            else
                gear_part->setArmorStatsFromName(item_name);
        } else if (type == PouchItemType::Food) {
            if (item) {
                gear_part->setParamType(3);

                CookEffectDisplayInfo effect_info;
                al::ByamlIter iter;
                if (info_data->getActorIter(&iter, item_name.cstr(), true) &&
                    info_data->hasTag(iter, 0x30a3552e)) {
                    fillCookEffectDisplayInfo(item, &effect_info);
                    mItemStatText.copy(name);
                    mCookEffectId = effect_info.effect_id;
                    mCookEffectLevel = effect_info.effect_level;
                } else {
                    getCureItemEffectInfo(item_name, &effect_info);
                }
                setCookEffectInfoWithGauge(gear_part, effect_info);
            } else {
                gear_part->setParamType(0);
            }
        } else if (type == PouchItemType::Material) {
            al::ByamlIter iter;
            if (info_data->getActorIter(&iter, item_name.cstr(), true) &&
                info_data->hasTag(iter, 0x14185415)) {
                gear_part->setParamType(3);
                gear_part->setHitPointRecover(getItemHitPointRecover(item_name));
            } else {
                gear_part->setParamType(0);
            }
        } else {
            gear_part->setParamType(0);

            if (type == PouchItemType::KeyItem) {
                s32 hero_soul = findHeroSoulItemIndex(item_name);
                if (hero_soul != -1) {
                    s32 icon_index = getMessageGetCollectIconIndex(hero_soul);
                    if (icon_index >= 0) {
                        CheckAnimPart* part = mCheckAnimCount > static_cast<u32>(icon_index) ?
                                                  &mCheckAnims[icon_index] :
                                                  mCheckAnims;
                        part->startOpenAnim(false);
                        part->setCheckAnim(true, false);
                        mCompareValue = 9;
                    }
                }
            }
        }
    }

    if (mItemStatText.isEmpty())
        gear_part->setItemNameAndDescription(name);
    else
        gear_part->setCookNameAndDescription(name);
}

// NON_MATCHING: identical logic; the compiler orders the mode-selection comparisons differently and
// keeps the compared values in different places, so the blocks are laid out differently and the
// function is a few bytes shorter.
void ScreenMessageGet::refreshItemStatCompare() {
    if (!hasAnyEquipChangedFlag())
        return;
    if (mCompareValue == -1)
        return;

    PauseMenuDataMgr* mgr = PauseMenuDataMgr::instance();
    if (!mgr)
        return;

    if (mCompareValue == 9) {
        if (!isEquipChangedFlagSet(2))
            return;

        sead::FixedSafeString<64> name;
        getItemMessageBaseName(ksys::ui::UI::instance()->getMessage(), &name);

        s32 hero_soul = findHeroSoulItemIndex(name);
        if (hero_soul == -1)
            return;

        s32 icon_index = getMessageGetCollectIconIndex(hero_soul);
        if (icon_index < 0)
            return;

        if (icon_index == 5) {
            CheckAnimPart* part = mCheckAnimCount > 5 ? &mCheckAnims[5] : mCheckAnims;
            part->setCheckAnim(MapAppDataMgr::instance()->mIsDlcWarpMarkerPlaced, false);
        } else {
            CheckAnimPart* part = mCheckAnimCount > static_cast<u32>(icon_index) ?
                                      &mCheckAnims[icon_index] :
                                      mCheckAnims;

            bool checked;
            if (static_cast<u32>(icon_index - 6) <= 3)
                checked = true;
            else
                checked = mgr->isHeroSoulEnabled(name);
            part->setCheckAnim(checked, false);
        }
        return;
    }

    s32 mode;
    s32 value;
    s32 old_mode = 0;
    s32 new_mode = 0;
    if (isPouchItemArmor(static_cast<PouchItemType>(mCompareValue))) {
        if (!isEquipChangedFlagSet(1))
            return;

        sead::FixedSafeString<64> name;
        getItemMessageBaseName(ksys::ui::UI::instance()->getMessage(), &name);

        value = 0;
        if (ksys::act::InfoData* info_data = ksys::act::InfoData::instance()) {
            if (!mStatCompareText.isEmpty()) {
                value = ksys::act::getArmorDefenceAddLevel(info_data, mStatCompareText.cstr());
            } else {
                PouchItemType type = PauseMenuDataMgr::getType(name);
                const PouchItem* equipped = mgr->getEquippedItem(type);
                if (equipped)
                    value =
                        ksys::act::getArmorDefenceAddLevel(info_data, equipped->getName().cstr());
            }
        }

        mode = mCompareValue == 4 ? 3 : mCompareValue == 6 ? 5 : 4;
    } else {
        if (static_cast<u32>(mCompareValue) > 3)
            return;
        if (mCompareValue == 2)
            return;
        if (!isEquipChangedFlagSet(0))
            return;

        value = 0;
        new_mode = mCompareMax;
        const PouchItem* equipped = mgr->getEquippedItem(static_cast<PouchItemType>(mCompareValue));
        if (equipped) {
            WeaponStats stats;
            getWeaponStats(*equipped, &stats);
            value = stats.power;
            old_mode = stats.bow_add_value;
        }

        if (mCompareValue == 1)
            mode = 1;
        else if (mCompareValue == 3)
            mode = 2;
        else
            mode = 0;
    }

    s32 min_value = mCompareMin;
    mNumberPart0.setCompareValues(static_cast<u32>(mode), value, min_value, old_mode, new_mode);
    mNumberPart1.setCompareValues(static_cast<u32>(mode), value, min_value, old_mode, new_mode);
}

}  // namespace uking::ui
