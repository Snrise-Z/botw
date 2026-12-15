#include "Game/Actor/Action/actionSwimEnemyAnmBackBlownOffToPL.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

SwimEnemyAnmBackBlownOffToPL::SwimEnemyAnmBackBlownOffToPL(const InitArg& arg)
    : SwimEnemyAnmBackBlownOff(arg) {}

SwimEnemyAnmBackBlownOffToPL::~SwimEnemyAnmBackBlownOffToPL() = default;

bool SwimEnemyAnmBackBlownOffToPL::init_(sead::Heap* heap) {
    return SwimEnemyAnmBackBlownOff::init_(heap);
}

void SwimEnemyAnmBackBlownOffToPL::enter_(ksys::act::ai::InlineParamPack* params) {
    SwimEnemyAnmBackBlownOff::enter_(params);
}

void SwimEnemyAnmBackBlownOffToPL::leave_() {
    SwimEnemyAnmBackBlownOff::leave_();
}

void SwimEnemyAnmBackBlownOffToPL::loadParams_() {
    SwimEnemyAnmBackBlownOff::loadParams_();
}

void SwimEnemyAnmBackBlownOffToPL::calc_() {
    SwimEnemyAnmBackBlownOff::calc_();
}

void SwimEnemyAnmBackBlownOffToPL::getBlownOffDir(sead::Vector3f& out) const {
    const sead::Vector3f& player_pos = uking::act::getPlayerPosition();
    const sead::Vector3f& actor_pos = mActor->getMtx().getTranslation();
    const f32 player_x = player_pos.x;
    const f32 actor_x = actor_pos.x;
    const f32 player_z = player_pos.z;
    const f32 actor_z = actor_pos.z;
    sead::Vector3f dir(player_x - actor_x, 0.0f, player_z - actor_z);
    dir.normalize();
    out = dir;
}

}  // namespace uking::action
