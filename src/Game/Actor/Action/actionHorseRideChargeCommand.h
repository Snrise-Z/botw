#pragma once

#include "Game/Actor/Action/actionHorseRideSetGearCommand.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideCharge.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseRideChargeCommand : public HorseRideSetGearCommand {
    SEAD_RTTI_OVERRIDE(HorseRideChargeCommand, HorseRideSetGearCommand)
public:
    explicit HorseRideChargeCommand(const InitArg& arg);
    ~HorseRideChargeCommand() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool sendCommand(ksys::act::Actor& actor) override;

protected:
    void calc_() override;

    // 0x98: sends the enemy to charge at to the horse.
    MessageSenderHorseRideCharge mChargeSender;
};
KSYS_CHECK_SIZE_NX150(HorseRideChargeCommand, 0x108);

}  // namespace uking::action
