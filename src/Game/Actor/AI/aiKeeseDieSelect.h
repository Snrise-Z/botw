#pragma once

#include "Game/Actor/AI/aiDieSelectChemShockPlus.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KeeseDieSelect : public DieSelectChemShockPlus {
    SEAD_RTTI_OVERRIDE(KeeseDieSelect, DieSelectChemShockPlus)
public:
    explicit KeeseDieSelect(const InitArg& arg);
    ~KeeseDieSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void changeToDieState(s32 reaction_type, s32 damage_type, bool sp_hit,
                          bool silent_kill) override;
    void prepareDrop() override;

protected:
    void calc_() override;
};

}  // namespace uking::ai
