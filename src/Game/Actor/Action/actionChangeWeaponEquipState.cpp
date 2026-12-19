#include "Game/Actor/Action/actionChangeWeaponEquipState.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWeaponCommon.h"

namespace uking::action {

namespace {

// Values of NPC::mWeaponEquipState; they correspond to the EquipState parameter names.
constexpr s32 cEquipStateHold = 0;
constexpr s32 cEquipStateEquip = 1;
constexpr s32 cEquipStateInvisible = 2;

/// AS key whose value the NPC's weapon type is written to.
constexpr s32 cASKeyWeaponType = 44;

}  // namespace

ChangeWeaponEquipState::ChangeWeaponEquipState(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ChangeWeaponEquipState::~ChangeWeaponEquipState() = default;

bool ChangeWeaponEquipState::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ChangeWeaponEquipState::loadParams_() {
    getDynamicParam(&mEquipState_d, "EquipState");
}

bool ChangeWeaponEquipState::oneShot_() {
    auto* npc = sead::DynamicCast<act::NPC>(mActor);
    if (!npc)
        return false;

    if (mEquipState_d == "Hold") {
        npc->mWeaponEquipState = cEquipStateHold;

        auto* weapon_base = sead::DynamicCast<ksys::act::WeaponBase>(
            npc->getWeapons()->getProcLink(0).getProc(nullptr, nullptr));
        if (auto* weapon = sead::DynamicCast<act::Weapon>(weapon_base)) {
            // The AS key name is the weapon type the weapon's parameters name; the
            // weapon's profile is used as a fallback.
            const sead::SafeString weapon_type =
                weapon->getParam()->getRes().mGParamList->getWeaponCommon()->mNPCWeaponType.ref();
            if (weapon_type.isEmpty())
                mActor->getASList()->goLimpFromHeadShotMaybe(cASKeyWeaponType, weapon->getProfile(),
                                                             0);
            else
                mActor->getASList()->goLimpFromHeadShotMaybe(cASKeyWeaponType, weapon_type, 0);
            return true;
        }

        mActor->getASList()->goLimpFromHeadShotMaybe(cASKeyWeaponType, "", 0);
        return true;
    }

    if (mEquipState_d == "Equip") {
        npc->mWeaponEquipState = cEquipStateEquip;
        mActor->getASList()->goLimpFromHeadShotMaybe(cASKeyWeaponType, "", 0);
        return true;
    }

    if (mEquipState_d == "Invisible") {
        npc->mWeaponEquipState = cEquipStateInvisible;
        mActor->getASList()->goLimpFromHeadShotMaybe(cASKeyWeaponType, "", 0);
        return true;
    }

    return false;
}

}  // namespace uking::action
