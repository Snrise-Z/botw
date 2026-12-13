#pragma once

#include "Game/Actor/Action/actionHorseRideCommand.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideStop.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseRideStopCommand : public HorseRideCommand {
    SEAD_RTTI_OVERRIDE(HorseRideStopCommand, HorseRideCommand)
public:
    explicit HorseRideStopCommand(const InitArg& arg);
    ~HorseRideStopCommand() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool sendCommand(ksys::act::Actor& actor) override;

protected:
    void calc_() override;

    // 0x58: sends the stop command to the horse.
    MessageSenderHorseRideStop mSender;
};
KSYS_CHECK_SIZE_NX150(HorseRideStopCommand, 0x70);

}  // namespace uking::action
