#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Selects the child that allows or forbids spawning the enemy at its current position, based on
/// the auto placement areas.
class IsPlacementAreaEnemy : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(IsPlacementAreaEnemy, ksys::act::ai::Ai)
public:
    explicit IsPlacementAreaEnemy(const InitArg& arg);
    ~IsPlacementAreaEnemy() override;

    bool isFailed() const override;
    bool isFinished() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mCheckType_s{};
};
KSYS_CHECK_SIZE_NX150(IsPlacementAreaEnemy, 0x40);

}  // namespace uking::ai
