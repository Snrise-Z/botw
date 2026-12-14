#pragma once

#include "Game/Actor/Action/actionHorseRideCommand.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideCancel.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseRideCancelCommand : public HorseRideCommand {
    SEAD_RTTI_OVERRIDE(HorseRideCancelCommand, HorseRideCommand)
public:
    explicit HorseRideCancelCommand(const InitArg& arg);
    ~HorseRideCancelCommand() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool sendCommand(ksys::act::Actor& actor) override;

protected:
    void calc_() override;

    // 0x58: sends the cancel command to the horse.
    MessageSenderHorseRideCancel mCancelSender;
};
KSYS_CHECK_SIZE_NX150(HorseRideCancelCommand, 0x70);

}  // namespace uking::action
