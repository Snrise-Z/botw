#pragma once

#include "Game/Actor/AI/aiHorseRideChaseBattleMoveBase.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideGearZero.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideSetGear.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseRideChaseBattleAttackMove : public HorseRideChaseBattleMoveBase {
    SEAD_RTTI_OVERRIDE(HorseRideChaseBattleAttackMove, HorseRideChaseBattleMoveBase)
public:
    explicit HorseRideChaseBattleAttackMove(const InitArg& arg);
    ~HorseRideChaseBattleAttackMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    void changeGear(s32 gear) override;
    void changeToDefaultAction() override;
    bool isInDefaultAction() const override;

    // 0x90: sends the gear selected by calc_ to the horse.
    uking::action::MessageSenderHorseRideSetGear mSetGearSender;
    // 0xb0: sends the gear zero command to the horse when the gear is zero.
    uking::action::MessageSenderHorseRideGearZero mGearZeroSender;
};
KSYS_CHECK_SIZE_NX150(HorseRideChaseBattleAttackMove, 0xc8);

}  // namespace uking::ai
