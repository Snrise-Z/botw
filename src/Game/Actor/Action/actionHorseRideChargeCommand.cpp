#include "Game/Actor/Action/actionHorseRideChargeCommand.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

HorseRideChargeCommand::HorseRideChargeCommand(const InitArg& arg)
    : HorseRideSetGearCommand(arg), mChargeSender(*mActor) {}

HorseRideChargeCommand::~HorseRideChargeCommand() = default;

bool HorseRideChargeCommand::init_(sead::Heap* heap) {
    return HorseRideSetGearCommand::init_(heap);
}

void HorseRideChargeCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideSetGearCommand::enter_(params);
}

void HorseRideChargeCommand::leave_() {
    HorseRideSetGearCommand::leave_();
}

void HorseRideChargeCommand::loadParams_() {
    HorseRideSetGearCommand::loadParams_();
}

void HorseRideChargeCommand::calc_() {
    HorseRideSetGearCommand::calc_();
}

bool HorseRideChargeCommand::sendCommand(ksys::act::Actor& actor) {
    auto* link = uking::ai::getEnemyTargetLink(mActor);
    if (!link)
        return false;

    mChargeSender.mData.mCriticalSection.lock();
    mChargeSender.mData.mTargetLink = *link;
    mChargeSender.mData.mKeepDistance = 0.0f;
    mChargeSender.mData.mCriticalSection.unlock();

    if (!mChargeSender.sendMessageToActor(actor, true))
        return false;

    return HorseRideSetGearCommand::sendCommand(actor);
}

}  // namespace uking::action
