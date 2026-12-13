#pragma once

#include "Game/Actor/Action/actionHorseRideSetGearCommand.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideMoveTo.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseRideMoveToCommand : public HorseRideSetGearCommand {
    SEAD_RTTI_OVERRIDE(HorseRideMoveToCommand, HorseRideSetGearCommand)
public:
    explicit HorseRideMoveToCommand(const InitArg& arg);
    ~HorseRideMoveToCommand() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool sendCommand(ksys::act::Actor& actor) override;

protected:
    void calc_() override;

    // 0x98: sends the target position to the horse.
    MessageSenderHorseRideMoveTo mSender;
};
KSYS_CHECK_SIZE_NX150(HorseRideMoveToCommand, 0x100);

}  // namespace uking::action
