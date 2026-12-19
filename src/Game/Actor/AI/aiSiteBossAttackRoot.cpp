#include "Game/Actor/AI/aiSiteBossAttackRoot.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::ai {

/// The actor names that correspond to the EquipWeapon static parameter values. Index 4 is unused.
const char* sWeaponActorNames[] = {
    "Weapon_Bow_022",
    "Enemy_SiteBoss_Sword_Weapon",
    "Enemy_SiteBoss_Lsword_Weapon",
    "Enemy_SiteBoss_Spear_Weapon",
    nullptr,
};

SiteBossAttackRoot::SiteBossAttackRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SiteBossAttackRoot::~SiteBossAttackRoot() = default;

bool SiteBossAttackRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SiteBossAttackRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void SiteBossAttackRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SiteBossAttackRoot::loadParams_() {
    getStaticParam(&mEquipWeapon_s, "EquipWeapon");
}

void SiteBossAttackRoot::calc_() {
    if (!sead::IsDerivedFrom<ksys::act::Actor>(mWeaponLinks[0].getProc(nullptr, nullptr)))
        changeToBowOrCreateWeaponActor(*mEquipWeapon_s, 0);

    if (getEquippedWeaponTypeBySlot(getActor(), 0) == -1)
        equipCreatedWeapon(*mEquipWeapon_s);

    switch (*mEquipWeapon_s) {
    case 0:
        changeToBowEquipped();
        break;
    case 1:
        changeToSmallSwordEquipped();
        break;
    case 2:
        changeToBigSwordEquipped();
        break;
    case 3:
        changeToSpearEquipped();
        break;
    default:
        break;
    }
}

void SiteBossAttackRoot::changeToBowOrCreateWeaponActor(int equipWeapon, int slot) {
    if (equipWeapon == 0) {
        changeToBowEquipped();
        return;
    }

    if (slot > 1)
        return;

    auto& handle = mWeaponHandles[slot];
    if (handle.isAllocatedOrFailed()) {
        if (!handle.hasProcCreationFailed()) {
            if (!handle.isProcReady())
                return;

            auto* actor = sead::DynamicCast<ksys::act::Actor>(handle.getProc());
            mWeaponLinks[slot].acquire(actor, false);
            return;
        }

        handle.deleteProcIfFailed();
    }

    if (equipWeapon > 4)
        return;

    ksys::act::ActorCreator::instance()->requestCreateActor(
        sWeaponActorNames[equipWeapon], ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        &handle, nullptr, nullptr, 1);
}

void SiteBossAttackRoot::equipCreatedWeapon(int equipWeapon) {
    if (equipWeapon == 0 || equipWeapon > 3)
        return;

    if (!sead::IsDerivedFrom<ksys::act::Actor>(mWeaponLinks[0].getProc(nullptr, nullptr)))
        return;

    auto* actor = sead::DynamicCast<ksys::act::Actor>(mWeaponLinks[0].getProc(nullptr, nullptr));
    auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(actor);

    if (mWeaponHandles[0].isProcReady())
        mWeaponHandles[0].releaseAndWakeProc();
    else if (weapon)
        weapon->wakeUp(ksys::act::BaseProc::SleepWakeReason::Normal);

    equipWeaponActor(getActor(), weapon, 0);
}

void SiteBossAttackRoot::changeToBowEquipped() {
    if (isCurrentChild("弓装備"))
        return;

    // Bit 1 is set while the small sword is equipped and cleared for the other weapons.
    if (auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(getActor()))
        site_boss->mStateFlags.resetBit(1);

    ksys::act::ai::InlineParamPack pack;
    pack.addBool(false, "IsAttackPatternFixed", -1);
    changeChild("弓装備", &pack);
}

void SiteBossAttackRoot::changeToSmallSwordEquipped() {
    if (isCurrentChild("小剣装備"))
        return;

    if (auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(getActor()))
        site_boss->mStateFlags.setBit(1);

    ksys::act::ai::InlineParamPack pack;
    pack.addBool(false, "IsAttackPatternFixed", -1);
    changeChild("小剣装備", &pack);
}

void SiteBossAttackRoot::changeToBigSwordEquipped() {
    if (isCurrentChild("大剣装備"))
        return;

    // Bit 1 is set while the small sword is equipped and cleared for the other weapons.
    if (auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(getActor()))
        site_boss->mStateFlags.resetBit(1);

    ksys::act::ai::InlineParamPack pack;
    pack.addBool(false, "IsAttackPatternFixed", -1);
    changeChild("大剣装備", &pack);
}

void SiteBossAttackRoot::changeToSpearEquipped() {
    if (isCurrentChild("槍装備"))
        return;

    // Bit 1 is set while the small sword is equipped and cleared for the other weapons.
    if (auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(getActor()))
        site_boss->mStateFlags.resetBit(1);

    ksys::act::ai::InlineParamPack pack;
    pack.addBool(false, "IsAttackPatternFixed", -1);
    changeChild("槍装備", &pack);
}

}  // namespace uking::ai
