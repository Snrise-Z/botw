#include "Game/Actor/Action/actionHorseRideSetGearCommand.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

HorseRideSetGearCommand::HorseRideSetGearCommand(const InitArg& arg)
    : HorseRideCommand(arg), mSetGearSender(*mActor), mGearZeroSender(*mActor) {}

HorseRideSetGearCommand::~HorseRideSetGearCommand() = default;

bool HorseRideSetGearCommand::init_(sead::Heap* heap) {
    return HorseRideCommand::init_(heap);
}

void HorseRideSetGearCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideCommand::enter_(params);
}

void HorseRideSetGearCommand::leave_() {
    HorseRideCommand::leave_();
}

void HorseRideSetGearCommand::loadParams_() {
    HorseRideCommand::loadParams_();
    getStaticParam(&mGear_s, "Gear");
}

void HorseRideSetGearCommand::calc_() {
    HorseRideCommand::calc_();
}

bool HorseRideSetGearCommand::sendCommand(ksys::act::Actor& actor) {
    const s32 gear = *mGear_s;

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
