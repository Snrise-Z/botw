#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class EnemyHideShootingBattle : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyHideShootingBattle, ksys::act::ai::Ai)
public:
    explicit EnemyHideShootingBattle(const InitArg& arg);
    ~EnemyHideShootingBattle() override;

    bool isFailed() const override;
    bool isChangeable() const override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    // 0x40
    bool mIsInCombat{};
    // 0x44
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
};
KSYS_CHECK_SIZE_NX150(EnemyHideShootingBattle, 0x50);

}  // namespace uking::ai
