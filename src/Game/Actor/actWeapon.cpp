#include "Game/Actor/actWeapon.h"
#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Damage/actClothReactionUnit.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/MagneComponent.h"
#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Event/eventDemoCall.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/Event/evtOrderParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGeneral.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectNpcEquipment.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWeaponCommon.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/Rumble.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/XLink/XLink.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2Util.h"

namespace uking::act {

WeaponModifierInfo::WeaponModifierInfo(const ui::PouchItem& item) {
    fromItem(item);
}

void WeaponModifierInfo::fromItem(const ui::PouchItem& item) {
    if (item.getType() <= ui::PouchItemType::Shield) {
        set(item.getWeaponData().mModifier, item.getWeaponData().mModifierValue);
    } else {
        flags.setDirect(0);
        value = 0;
    }
}

int WeaponModifierInfo::getAddLife() const {
    if (flags.isOff(WeaponModifier::AddLife))
        return 0;
    return getLifeMultiplier() * value;
}

int WeaponModifierInfo::getLifeMultiplier() {
    return 100;
}

void WeaponModifierInfo::loadPorchSwordFlag(int idx) {
    set(ksys::gdt::getFlag_PorchSword_FlagSp(idx), ksys::gdt::getFlag_PorchSword_ValueSp(idx));
}

void WeaponModifierInfo::loadPorchShieldFlag(int idx) {
    set(ksys::gdt::getFlag_PorchShield_FlagSp(idx), ksys::gdt::getFlag_PorchShield_ValueSp(idx));
}

void WeaponModifierInfo::loadPorchBowFlag(int idx) {
    set(ksys::gdt::getFlag_PorchBow_FlagSp(idx), ksys::gdt::getFlag_PorchBow_ValueSp(idx));
}

void WeaponModifierInfo::savePorchSwordFlag(int idx) const {
    ksys::gdt::setFlag_PorchSword_FlagSp(flags.getDirect(), idx);
    ksys::gdt::setFlag_PorchSword_ValueSp(value, idx);
}

void WeaponModifierInfo::savePorchShieldFlag(int idx) const {
    ksys::gdt::setFlag_PorchShield_FlagSp(flags.getDirect(), idx);
    ksys::gdt::setFlag_PorchShield_ValueSp(value, idx);
}

void WeaponModifierInfo::savePorchBowFlag(int idx) const {
    ksys::gdt::setFlag_PorchBow_FlagSp(flags.getDirect(), idx);
    ksys::gdt::setFlag_PorchBow_ValueSp(value, idx);
}

void WeaponModifierInfo::loadEquipStandSwordFlag(int idx) {
    set(ksys::gdt::getFlag_EquipStandSword_FlagSp(idx),
        ksys::gdt::getFlag_EquipStandSword_ValueSp(idx));
}

void WeaponModifierInfo::loadEquipStandShieldFlag(int idx) {
    set(ksys::gdt::getFlag_EquipStandShield_FlagSp(idx),
        ksys::gdt::getFlag_EquipStandShield_ValueSp(idx));
}

void WeaponModifierInfo::loadEquipStandBowFlag(int idx) {
    set(ksys::gdt::getFlag_EquipStandBow_FlagSp(idx),
        ksys::gdt::getFlag_EquipStandBow_ValueSp(idx));
}

void WeaponModifierInfo::saveEquipStandSwordFlag(int idx) const {
    ksys::gdt::setFlag_EquipStandSword_FlagSp(flags.getDirect(), idx);
    ksys::gdt::setFlag_EquipStandSword_ValueSp(value, idx);
}

void WeaponModifierInfo::saveEquipStandShieldFlag(int idx) const {
    ksys::gdt::setFlag_EquipStandShield_FlagSp(flags.getDirect(), idx);
    ksys::gdt::setFlag_EquipStandShield_ValueSp(value, idx);
}

void WeaponModifierInfo::saveEquipStandBowFlag(int idx) const {
    ksys::gdt::setFlag_EquipStandBow_FlagSp(flags.getDirect(), idx);
    ksys::gdt::setFlag_EquipStandBow_ValueSp(value, idx);
}

void WeaponModifierInfo::addModifierParams(ksys::act::InstParamPack& params) const {
    params->add(value, "AddParam");
    params->add(int(flags.getDirect()), "AddSpecialFlag");
}

void WeaponModifierInfo::addModifierParams(WeaponModifierInfo* self,
                                           ksys::evt::OrderParam& params) {
    s32 value = 0;
    u32 flags = 0;
    if (self) {
        value = self->value;
        flags = self->flags.getDirect();
    }

    params.addParamInt(value, uking::event::getStr_SharpWeaponAddValue());
    params.addParamInt(flags, uking::event::getStr_SharpWeaponAddType());
}

void WeaponModifierInfo::addModifierParams(WeaponModifierInfo* self,
                                           ksys::act::ai::InlineParamPack& params) {
    s32 value = 0;
    u32 flags = 0;
    if (self) {
        value = self->value;
        flags = self->flags.getDirect();
    }

    params.addInt(value, uking::event::getStr_SharpWeaponAddValue(), -1);
    params.addInt(flags, uking::event::getStr_SharpWeaponAddType(), -1);
}

void WeaponModifierInfo::set(u32 type_, u32 value_) {
    flags.setDirect(type_);
    value = value_;
}

bool WeaponModifierRanges::loadTierBlue(const sead::SafeString& actor) {
    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return false;

    al::ByamlIter iter;
    if (!info->getActorIter(&iter, actor.cstr()))
        return false;

    addAtkMin = ksys::act::getWeaponCommonSharpWeaponAddAtkMin(iter);
    addAtkMax = ksys::act::getWeaponCommonSharpWeaponAddAtkMax(iter);

    addLifeMin = ksys::act::getWeaponCommonSharpWeaponAddLifeMin(iter);
    addLifeMax = ksys::act::getWeaponCommonSharpWeaponAddLifeMax(iter);

    addCrit = ksys::act::getWeaponCommonSharpWeaponAddCrit(iter);

    addGuardMin = ksys::act::getWeaponCommonSharpWeaponAddGuardMin(iter);
    addGuardMax = ksys::act::getWeaponCommonSharpWeaponAddGuardMax(iter);

    return true;
}

bool WeaponModifierRanges::loadTierYellow(const sead::SafeString& actor) {
    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return false;

    al::ByamlIter iter;
    if (!info->getActorIter(&iter, actor.cstr()))
        return false;

    isTierYellow = true;

    addAtkMin = ksys::act::getWeaponCommonPoweredSharpAddAtkMin(iter);
    addAtkMax = ksys::act::getWeaponCommonPoweredSharpAddAtkMax(iter);

    addLifeMin = ksys::act::getWeaponCommonPoweredSharpAddLifeMin(iter);
    addLifeMax = ksys::act::getWeaponCommonPoweredSharpAddLifeMax(iter);

    addGuardMin = ksys::act::getWeaponCommonPoweredSharpWeaponAddGuardMin(iter);
    addGuardMax = ksys::act::getWeaponCommonPoweredSharpWeaponAddGuardMax(iter);

    addThrowMin = ksys::act::getWeaponCommonPoweredSharpAddThrowMin(iter);
    addThrowMax = ksys::act::getWeaponCommonPoweredSharpAddThrowMax(iter);

    addSpreadFire = ksys::act::getWeaponCommonPoweredSharpAddSpreadFire(iter);
    addZoomRapid = ksys::act::getWeaponCommonPoweredSharpAddZoomRapid(iter);

    addRapidFireMin = ksys::act::getWeaponCommonPoweredSharpAddRapidFireMin(iter);
    addRapidFireMax = ksys::act::getWeaponCommonPoweredSharpAddRapidFireMax(iter);

    addSurfMaster = ksys::act::getWeaponCommonPoweredSharpAddSurfMaster(iter);

    return true;
}

WeaponModifier WeaponModifierRanges::getRandomModifier() const {
    u32 max = 1;
    WeaponModifier modifier = WeaponModifier::None;

    if (addAtkMin > 0) {
        modifier = WeaponModifier::AddAtk;
        ++max;
    }

    if (addLifeMin > 0) {
        const u32 x = sead::GlobalRandom::instance()->getU32(max);
        if (x == 0) {
            modifier = WeaponModifier::AddLife;
            ++max;
        }
    }

    if (addCrit && sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddCrit;
        ++max;
    }

    if (addGuardMin > 0 && sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddGuard;
        ++max;
    }

    if ((addThrowMin != 1.0 || addThrowMax != 1.0) &&
        sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddThrow;
        ++max;
    }

    if (addSpreadFire && sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddSpreadFire;
        ++max;
    }

    if (addZoomRapid && sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddZoomRapid;
        ++max;
    }

    if ((addRapidFireMin != 1.0 || addRapidFireMax != 1.0) &&
        sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddRapidFire;
        ++max;
    }

    if (addSurfMaster && sead::GlobalRandom::instance()->getU32(max) == 0) {
        modifier = WeaponModifier::AddSurfMaster;
        ++max;
    }

    return modifier;
}

bool WeaponModifierRanges::isConfigValid() const {
    if (addAtkMin <= 0 && addLifeMin <= 0 && !addCrit && addGuardMin <= 0 && addThrowMin == 1.0 &&
        addThrowMax == 1.0 && !addSpreadFire && !addZoomRapid && addRapidFireMin == 1.0 &&
        addRapidFireMax == 1.0 && !addSurfMaster) {
        return false;
    }

    if (addAtkMin < 0 || (addAtkMin > 0 && addAtkMin > addAtkMax))
        return false;

    if (addLifeMin < 0 || (addLifeMin > 0 && addLifeMin > addLifeMax))
        return false;

    if (addThrowMin < 0.0 || (addThrowMin > 0.0 && addThrowMin > addThrowMax))
        return false;

    if (addRapidFireMin < 0.0 || (addRapidFireMin > 0.0 && addRapidFireMin > addRapidFireMax))
        return false;

    return true;
}

bool WeaponModifierInfo::pickRandomBlueModifierAmiibo(const sead::SafeString& actor) {
    if (!ksys::act::InfoData::instance())
        return false;

    WeaponModifierRanges ranges;
    if (!ranges.loadTierBlue(actor))
        return false;

    return pickRandomModifierAmiibo(ranges);
}

bool WeaponModifierInfo::pickRandomModifierAmiibo(const WeaponModifierRanges& ranges) {
    const auto modifier = ranges.getRandomModifier();
    switch (modifier) {
    case WeaponModifier::None:
        return false;
    case WeaponModifier::AddAtk:
        if (ranges.addAtkMax > 0)
            setModifier(WeaponModifier::AddAtk, ranges.addAtkMax);
        return true;
    case WeaponModifier::AddLife:
        if (ranges.addLifeMax > 0)
            setModifier(WeaponModifier::AddLife, ranges.addLifeMax);
        return true;
    case WeaponModifier::AddThrow:
        if (ranges.addThrowMax > 0.0)
            setModifierFloat(WeaponModifier::AddThrow, ranges.addThrowMax);
        return true;
    case WeaponModifier::AddSpreadFire:
        setModifier(WeaponModifier::AddSpreadFire, 5);
        return true;
    case WeaponModifier::AddRapidFire:
        if (ranges.addRapidFireMin > 0.0)
            setModifierFloat(WeaponModifier::AddRapidFire, ranges.addRapidFireMin);
        return true;
    case WeaponModifier::AddSurfMaster: {
        if (!ksys::act::GlobalParameter::instance())
            return true;
        auto* param = ksys::act::GlobalParameter::instance()->getGlobalParam();
        if (param && param->mShieldSurfMasterFrictionRatio.ref() > 0.0) {
            setModifierFloat(WeaponModifier::AddSurfMaster,
                             param->mShieldSurfMasterFrictionRatio.ref());
        }
        return true;
    }
    case WeaponModifier::AddGuard:
        if (ranges.addGuardMax > 0) {
            /// @bug This is supposed to be WeaponModifier::AddGuard.
            setModifier(WeaponModifier::AddLife, ranges.addGuardMax);
        }
        return true;
    default:
        flags = modifier;
        value = 0;
        return true;
    }
}

bool WeaponModifierInfo::pickRandomYellowModifierAmiibo(const sead::SafeString& actor) {
    if (!ksys::act::InfoData::instance())
        return false;

    WeaponModifierRanges ranges;
    if (!ranges.loadTierYellow(actor))
        return false;

    return pickRandomModifierAmiibo(ranges);
}

// NON_MATCHING: isConfigValid() somehow does not match when inlined (but matches the Wii U version)
bool WeaponModifierInfo::pickRandomBlueModifierTbox(const sead::SafeString& actor) {
    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return false;

    al::ByamlIter iter;
    if (!info->getActorIter(&iter, actor.cstr()))
        return false;

    WeaponModifierRanges ranges;
    if (!ranges.loadTierBlue(actor))
        return false;

    if (!ranges.isConfigValid())
        return false;

    return pickRandomModifier(ranges);
}

bool WeaponModifierInfo::pickRandomModifier(const WeaponModifierRanges& ranges) {
    const auto modifier = ranges.getRandomModifier();
    if (modifier == WeaponModifier::None)
        return false;

    if (ranges.isTierYellow)
        flags.set(WeaponModifier::IsYellow);

    switch (modifier) {
    case WeaponModifier::AddAtk: {
        const auto min = ranges.addAtkMin;
        const auto max = ranges.addAtkMax;
        const auto val = sead::GlobalRandom::instance()->getS32Range(min, max + 1);
        if (val > 0)
            setModifier(WeaponModifier::AddAtk, val);
        return true;
    }
    case WeaponModifier::AddLife: {
        const auto min = ranges.addLifeMin;
        const auto max = ranges.addLifeMax;
        const auto val = sead::GlobalRandom::instance()->getS32Range(min, max + 1);
        if (val > 0)
            setModifier(WeaponModifier::AddLife, val);
        return true;
    }
    case WeaponModifier::AddThrow: {
        const auto val =
            sead::GlobalRandom::instance()->getF32Range(ranges.addThrowMin, ranges.addThrowMax);
        if (val > 0)
            setModifierFloat(WeaponModifier::AddThrow, val);
        return true;
    }
    case WeaponModifier::AddSpreadFire:
        setModifier(WeaponModifier::AddSpreadFire, 5);
        return true;
    case WeaponModifier::AddRapidFire: {
        const auto val = sead::GlobalRandom::instance()->getF32Range(ranges.addRapidFireMin,
                                                                     ranges.addRapidFireMax);
        if (val > 0)
            setModifierFloat(WeaponModifier::AddRapidFire, val);
        return true;
    }
    case WeaponModifier::AddSurfMaster: {
        if (!ksys::act::GlobalParameter::instance())
            return true;
        auto* param = ksys::act::GlobalParameter::instance()->getGlobalParam();
        if (param && param->mShieldSurfMasterFrictionRatio.ref() > 0.0) {
            setModifierFloat(WeaponModifier::AddSurfMaster,
                             param->mShieldSurfMasterFrictionRatio.ref());
        }
        return true;
    }
    case WeaponModifier::AddGuard: {
        const auto min = ranges.addGuardMin;
        const auto max = ranges.addGuardMax;
        const auto val = sead::GlobalRandom::instance()->getS32Range(min, max + 1);
        if (val > 0)
            setModifier(WeaponModifier::AddGuard, val);
        return true;
    }
    default:
        flags = modifier;
        value = 0;
        return true;
    }
}

bool WeaponModifierRanges::loadTierBlue(const ksys::res::GParamList& gparamlist) {
    const auto* param = gparamlist.getWeaponCommon();
    addAtkMin = param->mSharpWeaponAddAtkMin.ref();
    addAtkMax = param->mSharpWeaponAddAtkMax.ref();
    addLifeMin = param->mSharpWeaponAddLifeMin.ref();
    addLifeMax = param->mSharpWeaponAddLifeMax.ref();
    addCrit = param->mSharpWeaponAddCrit.ref();
    addGuardMin = param->mSharpWeaponAddGuardMin.ref();
    addGuardMax = param->mSharpWeaponAddGuardMax.ref();
    return true;
}

// NON_MATCHING: isConfigValid() somehow does not match when inlined (but matches the Wii U version)
bool WeaponModifierInfo::pickRandomBlueModifierActor(
    const ksys::act::ActorLinkConstDataAccess& acc) {
    WeaponModifierRanges ranges;
    const auto& gparamlist = *acc.getGParamList();
    if (ranges.loadTierBlue(gparamlist)) {
        static_cast<void>(acc.getName());
        if (ranges.isConfigValid())
            return pickRandomModifier(ranges);
    }
    return false;
}

// NON_MATCHING: isConfigValid() somehow does not match when inlined (but matches the Wii U version)
bool WeaponModifierInfo::pickRandomYellowModifierTbox(const sead::SafeString& actor) {
    auto* info = ksys::act::InfoData::instance();
    if (!info)
        return false;

    al::ByamlIter iter;
    if (!info->getActorIter(&iter, actor.cstr()))
        return false;

    WeaponModifierRanges ranges;
    if (!ranges.loadTierYellow(actor))
        return false;

    if (!ranges.isConfigValid())
        return false;

    return pickRandomModifier(ranges);
}

bool WeaponModifierRanges::loadTierYellow(const ksys::res::GParamList& gparamlist) {
    const auto* param = gparamlist.getWeaponCommon();
    isTierYellow = true;
    addAtkMin = param->mPoweredSharpAddAtkMin.ref();
    addAtkMax = param->mPoweredSharpAddAtkMax.ref();
    addLifeMin = param->mPoweredSharpAddLifeMin.ref();
    addLifeMax = param->mPoweredSharpAddLifeMax.ref();
    addGuardMin = param->mPoweredSharpWeaponAddGuardMin.ref();
    addGuardMax = param->mPoweredSharpWeaponAddGuardMax.ref();
    addThrowMin = param->mPoweredSharpAddThrowMin.ref();
    addThrowMax = param->mPoweredSharpAddThrowMax.ref();
    addSpreadFire = param->mPoweredSharpAddSpreadFire.ref();
    addZoomRapid = param->mPoweredSharpAddZoomRapid.ref();
    addRapidFireMin = param->mPoweredSharpAddRapidFireMin.ref();
    addRapidFireMax = param->mPoweredSharpAddRapidFireMax.ref();
    addSurfMaster = param->mPoweredSharpAddSurfMaster.ref();
    return true;
}

// NON_MATCHING: isConfigValid() somehow does not match when inlined (but matches the Wii U version)
bool WeaponModifierInfo::pickRandomYellowModifierActor(
    const ksys::act::ActorLinkConstDataAccess& acc) {
    WeaponModifierRanges ranges;
    const auto& gparamlist = *acc.getGParamList();
    if (ranges.loadTierYellow(gparamlist)) {
        static_cast<void>(acc.getName());
        if (ranges.isConfigValid())
            return pickRandomModifier(ranges);
    }
    return false;
}

void Weapon::initAtkBodies(bool use_throw_body) {
    const sead::SafeString atk_name = uking::act::getStr_Atk();
    if (!mPhysics)
        return;

    auto* group = mPhysics->findBodyGroupByName(atk_name);
    if (!group)
        return;

    const s32 player_idx = group->findBodyIndexByHavokName("AtkPlayerBody");
    const s32 enemy_idx = group->findBodyIndexByHavokName("AtkEnemyBody");
    const s32 npc_idx = group->findBodyIndexByHavokName("AtkNPCBody");

    if (player_idx >= 0) {
        mAtkPlayerBody = group->getRigidBody(player_idx);
        if (isThrowingWeapon() && use_throw_body) {
            const s32 throw_idx = group->findBodyIndexByHavokName("AtkPlayerThrowBody");
            if (throw_idx >= 0)
                mAtkPlayerBody = group->getRigidBody(throw_idx);
        }
    }

    if (enemy_idx >= 0)
        mAtkEnemyBody = group->getRigidBody(enemy_idx);

    if (npc_idx >= 0)
        mAtkNPCBody = group->getRigidBody(npc_idx);

    mAtkBody = nullptr;
}

bool Weapon::isTrueFormMasterSword() {
    if (!isMasterSword())
        return false;

    auto* mgr = DamageInfoMgr::instance();
    if (mgr && mgr->isTrueFormMasterSword())
        return true;

    return false;
}

bool Weapon::isArrowLoadingOrNocked() {
    if (mStateFlags.isOn(Flag::ArrowLoading))
        return true;

    if (!isBow())
        return false;

    return getConnectedCalcChild() != nullptr;
}

void Weapon::doAttackMaybe() {
    if (auto* chem = getChemicalStuff()) {
        if (isEquippedWeaponDataUpdateActiveMaybe())
            chem->setElementHitEnabledMaybe(false);
        else
            chem->setElementHitEnabledMaybe(true);
    }

    if (mAtkBody) {
        doShockwaveAttackMaybe();
        applyPendingAtkParamsMaybe();

        if (mAtkBody && ksys::phys::ContactLayer::SensorNoHit != mAtkBody->getContactLayer())
            cutGrassOnAttack();
    }
}

// NON_MATCHING: the original tests the two remaining actions with an or-and-compare bit test
// while this build tests them with an and-and-compare bit test.
void Weapon::postCalc() {
    if (mHolderDeleted)
        return;

    WeaponBase::postCalc();

    mStateFlags.change(Flag::IsHeld, isHeld());

    switch (mAction) {
    case 3:
        mModelEffectState = 1;
        break;
    case 4:
        mModelEffectState = 2;
        break;
    case 5:
        mModelEffectState = 0;
        break;
    default:
        if (mAction == 6 || mAction == 7)
            mModelEffectState = 0;
        break;
    }

    mHoldOffsetChangeFlags &= ~1;

    if (mMagneComponent)
        mMagneComponent->calcMagneGrab();

    if (mClothReactionUnit) {
        if (!static_cast<ksys::act::WeaponBase*>(this)->hasParentActor()) {
            // The cloth reactions can be torn down while the parent actor is checked.
            if (auto* unit = mClothReactionUnit)
                unit->calcGroundUnits();
        }
    }

    syncModelStateFromParent();
    updateScaleForBoundNpcOrEnemy();
}

void Weapon::syncModelStateFromParent() {
    // Weapon::hasParentActor(const ActorLinkConstDataAccess&) hides the inherited virtual method,
    // so the parent actor checks have to go through a WeaponBase reference.
    auto* const base = static_cast<ksys::act::WeaponBase*>(this);

    if (!base->hasParentActor())
        return;

    if (isParentPlayer()) {
        auto* parent = getParentActor();
        if (!parent)
            return;

        if (auto* player = sead::DynamicCast<PlayerBase>(parent)) {
            setModelColor(player->getDamageColor());
            setModelOpacityWithArrow(parent->getModelOpacity());
            setWarpEffectValueWithCalcChild(player->getWarpEffectValue());
        }

        auto* chem = parent->getChemicalStuff();
        if (!chem)
            return;

        setModelIceRatio(chem->mIceRatio);

        if (chem->mElementState == ksys::act::ElementState::Default) {
            if (auto* own_chem = getChemicalStuff()) {
                if (own_chem->mElementState == ksys::act::ElementState::Burning)
                    own_chem->resetElementState();
                own_chem->setElementActiveMaybe(true);
            }

            if (mXLink)
                mXLink->mFlags |= u32(ksys::xlink::ActorEffects::Flag::Frozen);
        }
        return;
    }

    if (isHeldByEnemy()) {
        auto* parent = getParentActor();
        if (!parent)
            return;

        setWarpEffectValueWithCalcChild(parent->getModelEffectAmount());

        if (auto* chem = parent->getChemicalStuff()) {
            setModelIceRatio(chem->mIceRatio);

            if (chem->mElementState == ksys::act::ElementState::Default) {
                if (auto* own_chem = getChemicalStuff()) {
                    if (own_chem->mElementState == ksys::act::ElementState::Burning)
                        own_chem->resetElementState();
                    own_chem->setElementActiveMaybe(true);
                }

                if (mXLink)
                    mXLink->mFlags |= u32(ksys::xlink::ActorEffects::Flag::Frozen);
            }
        }

        setModelOpacityWithArrow(parent->getModelOpacity());
        return;
    }

    if (isParentNpc() && mOpacityFadeRequested)
        applyOpacityFadeRequest();
}

// NON_MATCHING: the enemy equipment scale multiplications are scheduled differently before the
// call that the race scale comes from.
void Weapon::updateScaleForBoundNpcOrEnemy() {
    if (static_cast<ksys::act::WeaponBase*>(this)->hasParentActor())
        return;

    // Only actors that are either placed in the map or bound to another actor through a model
    // bind can be scaled from their holder's parameters.
    if (!mAiInhibitor) {
        if (!mMapObject || mMapObject->getFlags0().isOff(ksys::map::Object::Flag0::IsRegistered))
            return;
    }

    if (!getModelBindInfo())
        return;

    auto* holder = getModelBindInfo()->getBoundActorMaybe(this);
    if (!holder)
        return;

    if (ksys::act::isNPCProfile(holder)) {
        const sead::Vector3f base_scale = mWeaponScale;
        mScale = base_scale * getNpcEquipmentScale(holder, mNpcEquipSlotIndex);
    } else if (ksys::act::isEnemyProfile(holder)) {
        const auto* gparam = getParam()->getRes().mGParamList;
        const f32 enemy_scale = gparam->getWeaponCommon()->mEnemyEqScale.ref();
        const s32 weapon_type = mWeaponType;
        const sead::Vector3f scale = mWeaponScale * enemy_scale;
        mScale = scale * getEnemyRaceWeaponScaleByType(holder, &weapon_type);
    }
}

void Weapon::updateNoStrikeLightningFromParent() {
    auto* chem = getChemicalStuff();
    if (!chem)
        return;

    chem->setElementEnergyDisabled(false);

    if (!mParentLink.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mParentLink, &accessor);
    if (accessor.hasTag(0xf97d1393))
        chem->setElementEnergyDisabled(true);
}

void Weapon::removePhysicsBodyIfBroken() {
    if (static_cast<ksys::act::WeaponBase*>(this)->hasParentActor())
        static_cast<void>(getMainBody());

    s32* const life = getLife();
    if (life && *life < 1 && mThrowRigidBody && mThrowRigidBody->isAddedToWorld())
        mThrowRigidBody->removeFromWorld();
}

s32 Weapon::getMaxHp() {
    const bool can_pull_giant_object = hasCanPullGiantObjectTag();
    const s32 max_hp = Actor::getMaxHp();
    if (can_pull_giant_object)
        return max_hp;

    s32 add_life = 0;
    if (mWeaponModifierInfo.flags.isOn(WeaponModifier::AddLife))
        add_life = mWeaponModifierInfo.value;
    return (max_hp + add_life) * WeaponModifierInfo::getLifeMultiplier();
}

DropData* Weapon::getDropData() {
    return mDropData;
}

bool Weapon::equip(s32 index, BaseProc* actor, const char* node_name, const char* pod_node_name,
                   bool a, bool b) {
    if (!WeaponBase::equip(index, actor, node_name, pod_node_name, a, b))
        return false;

    if (auto* lod = getLodState())
        lod->getFlags26().set(1);

    mDropParentLink.reset();
    return true;
}

bool Weapon::unequip() {
    if (!WeaponBase::unequip())
        return false;

    if (auto* lod = getLodState())
        lod->getFlags26().set(1);

    mDropParentLink.reset();
    return true;
}

bool Weapon::drop(const sead::Vector3f* pos, bool a, bool b, void* c, bool d) {
    prepareDrop(pos, false, false, c, false);
    return WeaponBase::drop(pos, a, b, c, d);
}

// NON_MATCHING: the logic is identical; only code generation differs. The compiler schedules the
// XLink singleton and property table loads in a different order and folds the property table index
// into a constant offset instead of keeping it in a register.
void Weapon::refreshEffects() {
    if (mXLink != nullptr && mXLink->mPropertyTable == XLink::sInstance->mPropertyTables[16]) {
        const f32 speed = mVelocity.length();

        f32 value = speed - mLastSpeed;
        if (value > -0.0001f && value < 0.0001f)
            value = 0.0f;

        mXLink->setPropertyValue(26, value, false);
        mLastSpeed = speed;
    }

    Actor::refreshEffects();
}

// NON_MATCHING: the logic is identical; only code generation differs. The compiler lays out the
// string comparisons and the attack name selection blocks in a different order and materialises
// the default attack name at the join point instead of initialising it in place.
void Weapon::emitAttackSLink(const sead::SafeString& action_name) {
    const char* slink_name = "PlayerAttackNormal1";

    if (action_name == "SetUp") {
        slink_name = "SetUp";
    } else if (action_name == "AttackSmall") {
        if (auto* parent = getParentActor()) {
            if (auto* player = sead::DynamicCast<PlayerBase>(parent)) {
                const s32 combo = player->getAttackComboCount();
                if (combo >= 3)
                    slink_name = "PlayerAttackNormal3";
                else if (combo == 2)
                    slink_name = "PlayerAttackNormal2";
            }
        }
    } else if (action_name == "AttackMiddle") {
        slink_name = "PlayerAttackFinish";
    } else if (action_name == "AttackLarge") {
        slink_name = "PlayerAttackCharged";
    } else if (action_name == "AttackJump") {
        slink_name = "PlayerAttackJump";
    } else if (action_name == "AttackCharging") {
        slink_name = "PlayerAttackCharging";
    } else if (action_name == "EnemyAttackSmall") {
        if (mWeaponSize == 3)
            slink_name = "BigEnemyAttack";
        else if (mWeaponSize == 1)
            slink_name = "LittleEnemyAttack";
        else
            slink_name = "MiddleEnemyAttack";
    } else if (action_name == "EnemyAttackSpecial") {
        if (mWeaponSize == 3)
            slink_name = "BigEnemyAttackSpecial";
        else if (mWeaponSize == 1)
            slink_name = "LittleEnemyAttackSpecial";
        else
            slink_name = "MiddleEnemyAttackSpecial";
    } else if (action_name == "NpcAttackNormal") {
        slink_name = "NpcAttackNormal";
    } else if (action_name == "NpcSpecial") {
        slink_name = "NpcSpecial";
    }

    sead::FixedSafeString<32> name(slink_name);

    xlink2::HandleSLink handle;
    if (name.findIndex("Attack") == -1) {
        handle = ksys::snd::searchAndEmitSLink(this, name.cstr(), false);
    } else {
        mAttackSLink = ksys::snd::searchAndEmitSLink(this, name.cstr(), false);
        mAttackSLinkRandom = sead::GlobalRandom::instance()->getF32Range(-1.0f, 1.0f);

        sead::FormatFixedSafeString<128> guardian_name("%s_Guardian", name.cstr());
        handle = ksys::snd::searchAndEmitSLink(this, guardian_name.cstr(), false);
    }

    if (!isParentPlayer())
        return;

    xlink2::HandleSLink* handle_to_register = &handle;
    if (handle.getEvent() == nullptr ||
        handle.getEvent()->getCreateId() != u32(handle.getCreateId())) {
        if (mAttackSLink.getEvent() == nullptr)
            return;
        if (mAttackSLink.getEvent()->getCreateId() != u32(mAttackSLink.getCreateId()))
            return;
        handle_to_register = &mAttackSLink;
    }

    ksys::snd::SoundMgr::instance()->registerHandle(handle_to_register);
}

// NON_MATCHING: the logic is identical; only code generation differs. The compiler tests the
// attack flag bit with a shift-and-test instead of a bit-field extract, devirtualises the
// resetPayload() calls, and schedules the independent setup blocks (chemical state, attack info,
// attack event selection, arrow receiver, model options) differently.
void Weapon::postSensorCalc() {
    if (mHolderDeleted)
        return;

    mAction = -1;
    mPendingData.action = -1;
    mResetFlag = 0;
    mPostSensorFlags = false;

    if (auto* chem = getChemicalStuff()) {
        if (chem->mEnergyDensity <= 0.0f) {
            const f32 discharge =
                getParam()->getRes().mGParamList->getGeneral()->mElectricalDischarge.ref();
            const f32 density = discharge * 1.3e-7f;
            if (density > 0.0f)
                chem->updateEnergyDensity(density, 1.0f, 1.0f);
        }

        if (isShield() && !isHeld() && mParentLink.hasProc()) {
            if (isParentPlayer() || isHeldByEnemy()) {
                if (auto* parent = getParentActor()) {
                    if (auto* dmg = sead::DynamicCast<DamageManagerBase>(parent->getDamageMgr())) {
                        ksys::act::ActorLinkConstDataAccess accessor;
                        static_cast<void>(dmg->getDamageSourceProcLink()->hasProc());
                    }
                }
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&mParentLink, &accessor);
                addChemicalPairs(accessor, chem, 4);
            }
        }

        if (isParentPlayer() && chem->mElementState == ksys::act::ElementState::Burning &&
            (chem->mFlags & (1u << 21))) {
            ui::showRuntimeTip(0xc);
        }
    }

    if (mMagneComponent != nullptr)
        mMagneComponent->updateMagneConnectEffectMtx();

    if (isParentPlayer() && hasAttackInfo(this)) {
        ksys::act::ActorLinkConstDataAccess player_accessor;
        PlayerInfo::getPlayerMaybe(&player_accessor);

        if (auto* info = getAttackInfo(this, 0)) {
            ksys::act::ActorLinkConstDataAccess hit_accessor;
            ksys::act::acquireActor(&info->mProcLink, &hit_accessor);

            const auto* weapon_common = getParam()->getRes().mGParamList->getWeaponCommon();
            const s32 level = weapon_common != nullptr ? s32(weapon_common->mIsBlunt.ref()) : 0;

            if (checkActorDamageFlag4AtLevel(hit_accessor, level) || (info->mFlags & 1)) {
                ksys::Rumble::instance()->__auto0(mAttackFlags.isOnBit(4), true);
                if (ksys::act::isEnemyProfile(&info->mProcLink)) {
                    const f32 rate = PlayerBase::getHitSlowRate(player_accessor);
                    ksys::VFR::instance()->setSlowTime(rate, 6);
                }
            }
        }
    }

    bool emitted = false;

    if (isWeaponType0Or1Or2() &&
        (!mFlags.isOnBit(ksys::act::WeaponBase::ParentHandlesAttackEvent) ||
         !static_cast<ksys::act::WeaponBase*>(this)->hasParentActor())) {
        if (auto* parent = getParentActor()) {
            if (auto* weapons = parent->getWeapons()) {
                ksys::act::AttackActionEvent event;

                if (!isFlagMaybe() || parent->getName() == "Enemy_Guardian_Mini_Practice") {
                    weapons->forestGiantStuff(&event, mWeaponSlotIndex, -1);
                } else {
                    const s32 side = getNeckSideIndexMatch(getParentActor(), mWeaponSlotIndex);
                    if (side >= 0)
                        weapons->forestGiantStuff(&event, mWeaponSlotIndex, side);
                }

                emitted = event.side_index != 0;
                if (emitted)
                    emitAttackSLink(event.name);

                updateAttackSLinkTransform();
                updateAttackSLinkSound();
            }
        }

        if (mWeaponHitNoDamageReceiver.mReceived) {
            mWeaponHitNoDamageReceiver.mReceived = false;
            mWeaponHitNoDamageReceiver.mLink.reset();
            mWeaponHitNoDamageReceiver.resetPayload();

            if (!emitted) {
                xlink2::Event* const slink_event = mAttackSLink.getEvent();
                if (slink_event != nullptr &&
                    slink_event->getCreateId() == u32(mAttackSLink.getCreateId())) {
                    xlink2::UserInstance* const user = slink_event->getUserInstance();
                    user->checkAndErrorCallInCalc(
                        "HandleSLink::fade(%s)",
                        xlink2::solveOffset<char>(slink_event->getAssetCallTable()->keyNamePos));
                    user->printLogFadeOrKill(
                        slink_event, "HandleSLink::fade(%s)",
                        xlink2::solveOffset<char>(slink_event->getAssetCallTable()->keyNamePos));
                    slink_event->fade(-1);
                }
            }
        }
    }

    if (isShield()) {
        if (isParentPlayer()) {
            if (mArrowHitShieldReceiver.mReceived) {
                mArrowHitShieldReceiver.mReceived = false;
                mArrowHitShieldReceiver.mLink.reset();
                mArrowHitShieldReceiver.resetPayload();
                ++mArrowHitShieldFrameCount;
            }
            if (isHeld())
                mArrowHitShieldFrameCount = 0;
        } else {
            mArrowHitShieldFrameCount = 0;
        }
    }

    if (mXLink != nullptr)
        mXLink->mFlags &= ~u32(ksys::xlink::ActorEffects::Flag::Frozen);

    if (auto* chem = getChemicalStuff())
        chem->setElementActiveMaybe(false);

    if (!isHeldByEnemy() && (mStateFlags.getDirect() & u16(Flag::ModelOptionsPendingMaybe)) != 0 &&
        mModel != nullptr) {
        updateModelRenderOptions(this, mModel);
        mStateFlags.reset(Flag::ModelOptionsPendingMaybe);
    }

    updateNoStrikeLightningFromParent();

    if (mMimiclyPending) {
        ksys::gfx::UkingModelRenderOptionsMgr::instance()->setMimiclyRatio(
            mModel, static_cast<f32>(mMimiclyCount), mMimiclyScale);
        mMimiclyPending = false;
    }

    m252_break();
}

}  // namespace uking::act
