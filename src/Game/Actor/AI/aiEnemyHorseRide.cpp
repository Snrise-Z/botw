#include "Game/Actor/AI/aiEnemyHorseRide.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

EnemyHorseRide::EnemyHorseRide(const InitArg& arg) : RideHorseNonPlayer(arg) {}

EnemyHorseRide::~EnemyHorseRide() = default;

bool EnemyHorseRide::init_(sead::Heap* heap) {
    return RideHorseNonPlayer::init_(heap);
}

void EnemyHorseRide::enter_(ksys::act::ai::InlineParamPack* params) {
    RideHorseNonPlayer::enter_(params);
}

void EnemyHorseRide::leave_() {
    RideHorseNonPlayer::leave_();
}

void EnemyHorseRide::clearHorseBind() {
    if (!mActor->isDelete())
        RideHorseNonPlayer::clearHorseBind();
}

bool EnemyHorseRide::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == 0x03000003)
        clearHorseBind();
    return false;
}

void EnemyHorseRide::loadParams_() {
    RideHorseNonPlayer::loadParams_();
    getStaticParam(&mUpperBodyASSlot_s, "UpperBodyASSlot");
    getStaticParam(&mLowerBodyASSlot_s, "LowerBodyASSlot");
}

}  // namespace uking::ai
