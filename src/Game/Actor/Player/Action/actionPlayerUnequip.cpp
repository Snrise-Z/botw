#include "Game/Actor/Player/Action/actionPlayerUnequip.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

PlayerUnequip::PlayerUnequip(const InitArg& arg) : PlayerAction(arg) {}

PlayerUnequip::~PlayerUnequip() = default;

bool PlayerUnequip::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerUnequip::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<uking::act::Player*>(getActor())->mPlayerFlags0 & 8))
        static_cast<uking::act::Player*>(getActor())->getWeapons();

    const bool wasClingingToWall =
        (static_cast<uking::act::Player*>(getActor())->mPlayerFlags4 & 2) != 0;
    const bool isSwimming = static_cast<uking::act::Player*>(getActor())->isSwimming();
    const u32 playerFlags3 = static_cast<uking::act::Player*>(getActor())->mPlayerFlags3;
    const bool isSquatting = static_cast<uking::act::Player*>(getActor())->isSquatting();

    PlayerAction::enter_(params);

    if (playerFlags3 & 0x400000)
        static_cast<uking::act::Player*>(getActor())->mEquipmentTypeName =
            static_cast<uking::act::Player*>(getActor())->getEquipmentTypeName(5);

    if (wasClingingToWall)
        static_cast<uking::act::Player*>(getActor())->mPlayerFlags4 |= 2;

    if (isSwimming)
        static_cast<uking::act::Player*>(getActor())->mStateFlags |= 0x400;

    static_cast<uking::act::Player*>(getActor())->mStateFlags |= 1;
    static_cast<uking::act::Player*>(getActor())->mPlayerFlags3 |= 4;

    if (!wasClingingToWall && !isSwimming &&
        static_cast<uking::act::Player*>(getActor())->isSurfingOnGround()) {
        if (static_cast<uking::act::Player*>(getActor())->isRidingMotorcycle()) {
            static_cast<uking::act::Player*>(getActor())
                ->switchToAnimSequenceMaybe("MotorcycleWait", true, -1.0f);
        } else if (static_cast<uking::act::Player*>(getActor())->isRidingHorse()) {
            static_cast<uking::act::Player*>(getActor())
                ->switchToAnimSequenceMaybe("HorseWait", true, -1.0f);
        } else if (isSquatting || mActor->getASList()->getCurrentASName(0, 0) == "SquatWait" ||
                   mActor->getASList()->getCurrentASName(0, 0) == "SquatMove") {
            static_cast<uking::act::Player*>(getActor())
                ->switchToAnimSequenceMaybe("SquatWait", true, -1.0f);
        } else if (mActor->getAiInhibitor() != nullptr ||
                   (mActor->getMapObject() != nullptr &&
                    mActor->getMapObject()->getFlags0().isOn(
                        ksys::map::Object::Flag0::IsRegistered))) {
            static_cast<uking::act::Player*>(getActor())
                ->switchToAnimSequenceMaybe("DemoWait", true, -1.0f);
        } else {
            static_cast<uking::act::Player*>(getActor())
                ->switchToAnimSequenceMaybe("Wait", true, -1.0f);
        }
    }

    {
        auto* player = static_cast<uking::act::Player*>(getActor());
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(getActor())->dispatchUnequipByNewEquipType();

    if (mActor->getASList()->getCurrentASName(2, 0) == "WeaponEquipOff")
        mActor->getASList()->invokeSequenceFunction(2, 0, &ksys::as::Sequence::setModelEffectAmount,
                                                    2.0f);
}

// NON_MATCHING: the branch layout differs only. This build places the map-object flag check
// inline between the weapon-slot block and the horse-riding check, whereas the original places it
// after the return path; this adds one unconditional branch and reuses the already loaded actor
// pointer for the horse-riding check. The logic and the instruction count are identical.
void PlayerUnequip::leave_() {
    static_cast<uking::act::Player*>(getActor())->mPlayerFlags0 &= ~0x80;
    static_cast<uking::act::Player*>(getActor())->resetPartialAnimSlotBonesMaybe();

    if (mActor->getAiInhibitor() != nullptr ||
        (mActor->getMapObject() != nullptr &&
         mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))) {
        if (!static_cast<uking::act::Player*>(getActor())->getWeapons()->isWeaponActive(0)) {
            ksys::evt::Manager::instance()->getActiveEvent();
            static_cast<uking::act::Player*>(getActor())->getWeapons()->setSlotActive(0, true);
        }
        if (!static_cast<uking::act::Player*>(getActor())->getWeapons()->isWeaponActive(1))
            static_cast<uking::act::Player*>(getActor())->getWeapons()->setSlotActive(1, true);
        if (!static_cast<uking::act::Player*>(getActor())->getWeapons()->isWeaponActive(2)) {
            ksys::evt::Manager::instance()->getActiveEvent();
            static_cast<uking::act::Player*>(getActor())->getWeapons()->setSlotActive(2, true);
        }
        if (!static_cast<uking::act::Player*>(getActor())->getWeapons()->isWeaponActive(3))
            static_cast<uking::act::Player*>(getActor())->getWeapons()->setSlotActive(3, true);
    }

    if (static_cast<uking::act::Player*>(getActor())->isRidingHorse())
        uking::act::onHorseRideActionLeave(static_cast<uking::act::Player*>(getActor()));
}

void PlayerUnequip::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (!static_cast<uking::act::Player*>(mActor)->isPlayingWeaponOrItemEquipAS()) {
        if (static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 & 0x80) {
            static_cast<uking::act::Player*>(mActor)->mPlayerFlags0 &= ~0x80;
            static_cast<uking::act::Player*>(mActor)->resetPartialAnimSlotBonesMaybe();
        }
        setFinished();
    }

    if (static_cast<uking::act::Player*>(mActor)->isRidingHorse())
        uking::act::onHorseRideActionCalc(static_cast<uking::act::Player*>(mActor));
}

bool PlayerUnequip::isChangeable() const {
    return false;
}

}  // namespace uking::action
