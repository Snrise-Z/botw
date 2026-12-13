#include "Game/Actor/Action/actionHorseRideMoveToCommand.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

HorseRideMoveToCommand::HorseRideMoveToCommand(const InitArg& arg)
    : HorseRideSetGearCommand(arg), mSender(*mActor) {}

HorseRideMoveToCommand::~HorseRideMoveToCommand() = default;

// The destructor is defined here so that clang can inline it into ~HorseRideMoveToCommand, like in
// the original.
MessageSenderHorseRideMoveTo::~MessageSenderHorseRideMoveTo() = default;

bool HorseRideMoveToCommand::init_(sead::Heap* heap) {
    return HorseRideSetGearCommand::init_(heap);
}

void HorseRideMoveToCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideSetGearCommand::enter_(params);
}

void HorseRideMoveToCommand::leave_() {
    HorseRideSetGearCommand::leave_();
}

void HorseRideMoveToCommand::loadParams_() {
    HorseRideSetGearCommand::loadParams_();
}

void HorseRideMoveToCommand::calc_() {
    HorseRideSetGearCommand::calc_();
}

bool HorseRideMoveToCommand::sendCommand(ksys::act::Actor& actor) {
    sead::Vector3f* target_pos = mTargetPos_d;

    mSender.mData.mCriticalSection.lock();
    mSender.mData.mTargetPos.set(*target_pos);
    mSender.mData.mCriticalSection.unlock();

    if (mSender.sendMessageToActor(actor, true))
        return HorseRideSetGearCommand::sendCommand(actor);
    return false;
}

}  // namespace uking::action
