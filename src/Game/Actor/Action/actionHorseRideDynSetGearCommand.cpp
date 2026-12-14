#include "Game/Actor/Action/actionHorseRideDynSetGearCommand.h"

namespace uking::action {

HorseRideDynSetGearCommand::HorseRideDynSetGearCommand(const InitArg& arg)
    : HorseRideCommand(arg), mSetGearSender(*mActor), mGearZeroSender(*mActor) {}

HorseRideDynSetGearCommand::~HorseRideDynSetGearCommand() = default;

bool HorseRideDynSetGearCommand::init_(sead::Heap* heap) {
    return HorseRideCommand::init_(heap);
}

void HorseRideDynSetGearCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideCommand::enter_(params);
}

void HorseRideDynSetGearCommand::leave_() {
    HorseRideCommand::leave_();
}

void HorseRideDynSetGearCommand::loadParams_() {
    HorseRideCommand::loadParams_();
    getDynamicParam(&mGear_d, "Gear");
}

void HorseRideDynSetGearCommand::calc_() {
    HorseRideCommand::calc_();
}

bool HorseRideDynSetGearCommand::sendCommand(ksys::act::Actor& actor) {
    const s32 gear = *mGear_d;

    act::MessageSender* sender;
    if (gear >= 1) {
        mSetGearSender.mGear = gear;
        sender = &mSetGearSender;
    } else if (gear == 0) {
        sender = &mGearZeroSender;
    } else {
        return true;
    }

    return sender->sendMessageToActor(actor, true);
}

}  // namespace uking::action
