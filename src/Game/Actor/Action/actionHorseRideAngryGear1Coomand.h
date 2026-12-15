#pragma once

#include "Game/Actor/Action/actionHorseRideCommand.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideAngryGear1.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseRideAngryGear1Coomand : public HorseRideCommand {
    SEAD_RTTI_OVERRIDE(HorseRideAngryGear1Coomand, HorseRideCommand)
public:
    explicit HorseRideAngryGear1Coomand(const InitArg& arg);
    ~HorseRideAngryGear1Coomand() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool sendCommand(ksys::act::Actor& actor) override;

protected:
    void calc_() override;

    // 0x58: sends the horse a command to ride at gear one while angry.
    MessageSenderHorseRideAngryGear1 mMessageSender;
};
KSYS_CHECK_SIZE_NX150(HorseRideAngryGear1Coomand, 0x70);

}  // namespace uking::action
