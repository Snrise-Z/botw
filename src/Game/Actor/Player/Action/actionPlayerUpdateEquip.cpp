#include "Game/Actor/Player/Action/actionPlayerUpdateEquip.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/actPlayerCreateMgr.h"

namespace uking::action {

PlayerUpdateEquip::PlayerUpdateEquip(const InitArg& arg) : PlayerAction(arg) {}

PlayerUpdateEquip::~PlayerUpdateEquip() = default;

bool PlayerUpdateEquip::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerUpdateEquip::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    auto* player = static_cast<uking::act::Player*>(mActor);
    player->mWaterFallClimbSpeed.value = 0.0f;
    player->mWaterFallClimbSpeed.prev_value = 0.0f;
}

void PlayerUpdateEquip::leave_() {}

void PlayerUpdateEquip::calc_() {
    static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (auto* mgr = uking::act::CreatePlayerEquipActorMgr::instance()) {
        if (mgr->areAllWeaponActorsReady()) {
            static_cast<uking::act::Player*>(mActor)->equipCreatedEquipmentActors();
            setFinished();
        }
    }
}

bool PlayerUpdateEquip::isChangeable() const {
    return false;
}

}  // namespace uking::action
