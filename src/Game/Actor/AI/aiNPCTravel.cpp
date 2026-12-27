#include "Game/Actor/AI/aiNPCTravel.h"

#include "Game/Actor/AI/aiNPCMoveUtils.h"
#include "Game/Actor/NPC/actTravelerRouteMover.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

NPCTravel::NPCTravel(const InitArg& arg) : NPCScheduleMove(arg) {}

NPCTravel::~NPCTravel() = default;

bool NPCTravel::init_(sead::Heap* heap) {
    return NPCScheduleMove::init_(heap);
}

void NPCTravel::enter_(ksys::act::ai::InlineParamPack* params) {
    NPCScheduleMove::enter_(params);
}

// NON_MATCHING: The NPC pointer uses a different register on the Hold path, and the two equipment
// string temporaries trade stack slots.
void NPCTravel::setWeaponHoldASKeyString() {
    act::NPC* npc;
    ksys::act::Schedule* schedule;
    if (!npc_move::getNpcAndSchedule(*this, npc, schedule))
        return;

    const sead::SafeString equipment = schedule->mNodeParams.mMoveEquipment;
    npc_move::applyTravelerEquipment(*this, npc, equipment);
}

bool NPCTravel::isNearRouteGoal() const {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (nav_mesh && nav_mesh->getState() == 2)
        return true;

    if (!mNPC->mTravelerRouteMover || !mNPC->mTravelerRouteMover->hasRail())
        return false;
    const auto& target = mNPC->mTravelerRouteMover->getCurrentPosition();
    const auto pos = mActor->getMtx().getTranslation();
    return sead::Vector2f(target.x - pos.x, target.z - pos.z).length() < 5.0f;
}

// NON_MATCHING: The animation distance scaling and epsilon comparison are scheduled differently
// around the preparation of the rail advance call.
bool NPCTravel::advanceAlongRail() {
    if (!mNPC->mTravelerRouteMover || !mNPC->mTravelerRouteMover->hasRail())
        return false;

    const auto& move = mActor->getASList()->getAnimDrivenMoveVec();
    sead::Vector2f delta(move.x, move.z);
    if (mActor->isUMii())
        delta *= mActor->getUMiiMoveScale();
    f32 distance = delta.length();
    if (distance < sead::Mathf::epsilon())
        distance = 0.05f;
    sead::BitFlag32 flags;
    mNPC->mTravelerRouteMover->advance(distance * 15.0f, nullptr, &flags);
    return flags.isOn(0x30);
}

// Traveler cleanup is performed by the pre-delete callback, not the schedule leave hook.
void NPCTravel::leave_() {}

void NPCTravel::loadParams_() {
    NPCScheduleMove::loadParams_();
    getStaticParam(&mWaitHorseReturnDist_s, "WaitHorseReturnDist");
    getStaticParam(&mGiveUpWaitHorseTime_s, "GiveUpWaitHorseTime");
}

}  // namespace uking::ai
