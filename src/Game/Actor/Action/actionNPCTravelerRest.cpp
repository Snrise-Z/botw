#include "Game/Actor/Action/actionNPCTravelerRest.h"

#include "Game/Actor/AI/aiNPCMoveUtils.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actSchedule.h"

namespace uking::action {

NPCTravelerRest::NPCTravelerRest(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCTravelerRest::~NPCTravelerRest() = default;

void NPCTravelerRest::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void NPCTravelerRest::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCTravelerRest::loadParams_() {
    getDynamicParam(&mIsWarpHorse_d, "IsWarpHorse");
}

// NON_MATCHING: The NPC pointer uses a different register on the Hold path, and the two equipment
// string temporaries trade stack slots.
void NPCTravelerRest::applyWeaponHoldMode() {
    act::NPC* npc;
    ksys::act::Schedule* schedule;
    if (!ai::npc_move::getNpcAndSchedule(*this, npc, schedule))
        return;

    // Traveler rest keeps the same equipment as travel, not the anchor's wait equipment.
    const sead::SafeString equipment = schedule->mNodeParams.mMoveEquipment;
    ai::npc_move::applyTravelerEquipment(*this, npc, equipment);
}

void NPCTravelerRest::calc_() {
    act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, 0.0f);
    act::reduceAngularVelocityByRatio(mActor, 0.0f);
}

}  // namespace uking::action
