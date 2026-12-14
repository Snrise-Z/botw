#include "Game/Actor/Action/actionHorseRideCancelCommand.h"

namespace uking::action {

HorseRideCancelCommand::HorseRideCancelCommand(const InitArg& arg)
    : HorseRideCommand(arg), mCancelSender(*mActor) {}

HorseRideCancelCommand::~HorseRideCancelCommand() = default;

bool HorseRideCancelCommand::init_(sead::Heap* heap) {
    return HorseRideCommand::init_(heap);
}

void HorseRideCancelCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideCommand::enter_(params);
}

void HorseRideCancelCommand::leave_() {
    HorseRideCommand::leave_();
}

void HorseRideCancelCommand::loadParams_() {
    HorseRideCommand::loadParams_();
}

void HorseRideCancelCommand::calc_() {
    HorseRideCommand::calc_();
}

bool HorseRideCancelCommand::sendCommand(ksys::act::Actor& actor) {
    return mCancelSender.sendMessageToActor(actor, true);
}

}  // namespace uking::action
