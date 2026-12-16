#include "Game/Actor/Action/actionSwimEnemyAnmBackBlownOffFromPL.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

SwimEnemyAnmBackBlownOffFromPL::SwimEnemyAnmBackBlownOffFromPL(const InitArg& arg)
    : SwimEnemyAnmBackBlownOff(arg) {}

SwimEnemyAnmBackBlownOffFromPL::~SwimEnemyAnmBackBlownOffFromPL() = default;

bool SwimEnemyAnmBackBlownOffFromPL::init_(sead::Heap* heap) {
    return SwimEnemyAnmBackBlownOff::init_(heap);
}

void SwimEnemyAnmBackBlownOffFromPL::enter_(ksys::act::ai::InlineParamPack* params) {
    SwimEnemyAnmBackBlownOff::enter_(params);
}

void SwimEnemyAnmBackBlownOffFromPL::leave_() {
    SwimEnemyAnmBackBlownOff::leave_();
}

void SwimEnemyAnmBackBlownOffFromPL::loadParams_() {
    SwimEnemyAnmBackBlownOff::loadParams_();
}

void SwimEnemyAnmBackBlownOffFromPL::calc_() {
    SwimEnemyAnmBackBlownOff::calc_();
}

void SwimEnemyAnmBackBlownOffFromPL::getBlownOffDir(sead::Vector3f& out) const {
    const sead::Vector3f& player_pos = uking::act::getPlayerPosition();
    const sead::Vector3f& actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f dir(actor_pos.x - player_pos.x, 0.0f, actor_pos.z - player_pos.z);
    dir.normalize();
    out = dir;
}

}  // namespace uking::action
