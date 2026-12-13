#include "Game/Actor/Action/actionHorseRideTurnCommand.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

HorseRideTurnCommand::HorseRideTurnCommand(const InitArg& arg)
    : HorseRideCommand(arg), mSender(*mActor) {}

HorseRideTurnCommand::~HorseRideTurnCommand() = default;

bool HorseRideTurnCommand::init_(sead::Heap* heap) {
    return HorseRideCommand::init_(heap);
}

void HorseRideTurnCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideCommand::enter_(params);
}

void HorseRideTurnCommand::leave_() {
    HorseRideCommand::leave_();
}

void HorseRideTurnCommand::loadParams_() {
    HorseRideCommand::loadParams_();
}

void HorseRideTurnCommand::calc_() {
    HorseRideCommand::calc_();
}

bool HorseRideTurnCommand::sendCommand(ksys::act::Actor& actor) {
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    sead::Vector3f direction = *mTargetPos_d - actor_pos;
    direction.normalize();

    mSender.mData.mCriticalSection.lock();
    mSender.mData.mDirection.set(direction);
    mSender.mData.mCriticalSection.unlock();

    return mSender.sendMessageToActor(actor, true);
}

}  // namespace uking::action
