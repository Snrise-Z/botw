#pragma once

#include "Game/Actor/Action/actionHorseRideCommand.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideGearZero.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideSetGear.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseRideSetGearCommand : public HorseRideCommand {
    SEAD_RTTI_OVERRIDE(HorseRideSetGearCommand, HorseRideCommand)
public:
    explicit HorseRideSetGearCommand(const InitArg& arg);
    ~HorseRideSetGearCommand() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool sendCommand(ksys::act::Actor& actor) override;

protected:
    void calc_() override;

    // static_param at offset 0x58
    const int* mGear_s{};
    // 0x60: sends the gear selected by the Gear parameter to the horse.
    MessageSenderHorseRideSetGear mSetGearSender;
    // 0x80: sends the gear zero command to the horse when the Gear parameter is zero.
    MessageSenderHorseRideGearZero mGearZeroSender;
};
KSYS_CHECK_SIZE_NX150(HorseRideSetGearCommand, 0x98);

}  // namespace uking::action
