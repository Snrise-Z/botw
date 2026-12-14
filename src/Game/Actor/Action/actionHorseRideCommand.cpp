#include "Game/Actor/Action/actionHorseRideCommand.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

HorseRideCommand::HorseRideCommand(const InitArg& arg) : HorseRideOneTimeCommandBase(arg) {}

HorseRideCommand::~HorseRideCommand() = default;

bool HorseRideCommand::init_(sead::Heap* heap) {
    return HorseRideOneTimeCommandBase::init_(heap);
}

void HorseRideCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mASName_s.isEmpty()) {
        if (auto* horse = uking::ai::getRideHorseActor(mActor))
            sendCommand(*horse);
        setFinished();
        return;
    }

    HorseRideOneTimeCommandBase::enter_(params);
    if (*mCommandTiming_s == 1) {
        if (auto* horse = uking::ai::getRideHorseActor(mActor))
            sendCommand(*horse);
    }
}

void HorseRideCommand::leave_() {
    HorseRideOneTimeCommandBase::leave_();
}

void HorseRideCommand::loadParams_() {
    HorseRideOneTimeCommandBase::loadParams_();
    getStaticParam(&mCommandTiming_s, "CommandTiming");
}

void HorseRideCommand::calc_() {
    HorseRideOneTimeCommandBase::calc_();
    if (*mCommandTiming_s == 0 && isFinishedParamAS(this)) {
        if (auto* horse = uking::ai::getRideHorseActor(mActor))
            sendCommand(*horse);
    }
}

bool HorseRideCommand::sendCommand(ksys::act::Actor&) {
    return true;
}

}  // namespace uking::action
