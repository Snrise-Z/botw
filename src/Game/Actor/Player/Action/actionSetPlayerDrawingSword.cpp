#include "Game/Actor/Player/Action/actionSetPlayerDrawingSword.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/Sound/sndEquipNoiseMgr.h"

namespace uking::action {

namespace {
// The weapon slot that holds the player's sword.
constexpr s32 cSwordSlot = 0;
}  // namespace

SetPlayerDrawingSword::SetPlayerDrawingSword(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetPlayerDrawingSword::~SetPlayerDrawingSword() = default;

bool SetPlayerDrawingSword::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SetPlayerDrawingSword::oneShot_() {
    auto* actor = mActor;
    if (sead::IsDerivedFrom<uking::act::Player>(actor)) {
        actor->getWeapons()->setSlotActive(cSwordSlot, false);
        ksys::snd::EquipNoiseMgr::instance()->setIsWeaponDrawn(false);
    }
    return true;
}

void SetPlayerDrawingSword::loadParams_() {}

}  // namespace uking::action
