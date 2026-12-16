#pragma once

#include "Game/Actor/AI/aiDieSelect.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DieSelectBombPlus : public DieSelect {
    SEAD_RTTI_OVERRIDE(DieSelectBombPlus, DieSelect)
public:
    explicit DieSelectBombPlus(const InitArg& arg);
    ~DieSelectBombPlus() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void changeToDieState(s32 reaction_type, s32 damage_type, bool sp_hit,
                          bool silent_kill) override;

protected:
    void calc_() override;
};

}  // namespace uking::ai
