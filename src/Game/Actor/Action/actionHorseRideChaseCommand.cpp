#include "Game/Actor/Action/actionHorseRideChaseCommand.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

HorseRideChaseCommand::HorseRideChaseCommand(const InitArg& arg)
    : HorseRideSetGearCommand(arg), mChaseSender(*mActor) {}

HorseRideChaseCommand::~HorseRideChaseCommand() = default;

bool HorseRideChaseCommand::init_(sead::Heap* heap) {
    return HorseRideSetGearCommand::init_(heap);
}

void HorseRideChaseCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideSetGearCommand::enter_(params);
}

void HorseRideChaseCommand::leave_() {
    HorseRideSetGearCommand::leave_();
}

void HorseRideChaseCommand::loadParams_() {
    HorseRideSetGearCommand::loadParams_();
    getStaticParam(&mChaseKeepDist_s, "ChaseKeepDist");
}

void HorseRideChaseCommand::calc_() {
    HorseRideSetGearCommand::calc_();
}

bool HorseRideChaseCommand::sendCommand(ksys::act::Actor& actor) {
    auto* link = uking::ai::getEnemyTargetLink(mActor);
    if (!link)
        return false;

    const f32 keep_dist = *mChaseKeepDist_s;
    mChaseSender.mData.mCriticalSection.lock();
    mChaseSender.mData.mTargetLink = *link;
    mChaseSender.mData.mKeepDistance = keep_dist;
    mChaseSender.mData.mCriticalSection.unlock();

    if (!mChaseSender.sendMessageToActor(actor, true))
        return false;

    return HorseRideSetGearCommand::sendCommand(actor);
}

}  // namespace uking::action
