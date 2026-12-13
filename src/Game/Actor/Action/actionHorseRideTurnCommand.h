#pragma once

#include "Game/Actor/Action/actionHorseRideCommand.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideTurn.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseRideTurnCommand : public HorseRideCommand {
    SEAD_RTTI_OVERRIDE(HorseRideTurnCommand, HorseRideCommand)
public:
    explicit HorseRideTurnCommand(const InitArg& arg);
    ~HorseRideTurnCommand() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool sendCommand(ksys::act::Actor& actor) override;

protected:
    void calc_() override;

    // 0x58: sends the direction the horse should turn towards.
    MessageSenderHorseRideTurn mSender;
};
KSYS_CHECK_SIZE_NX150(HorseRideTurnCommand, 0xc0);

}  // namespace uking::action
