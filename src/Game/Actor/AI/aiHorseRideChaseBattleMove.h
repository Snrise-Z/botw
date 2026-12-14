#pragma once

#include "Game/Actor/AI/aiHorseRideChaseBattleMoveBase.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseRideChaseBattleMove : public HorseRideChaseBattleMoveBase {
    SEAD_RTTI_OVERRIDE(HorseRideChaseBattleMove, HorseRideChaseBattleMoveBase)
public:
    explicit HorseRideChaseBattleMove(const InitArg& arg);
    ~HorseRideChaseBattleMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    void changeGear(s32 gear) override;
    void changeToDefaultAction() override;
    bool isInDefaultAction() const override;

    /// Changes to the "gear order" child, passing @a gear as an inline parameter.
    void changeToGearOrderChild(s32 gear);
};
KSYS_CHECK_SIZE_NX150(HorseRideChaseBattleMove, 0x90);

}  // namespace uking::ai
