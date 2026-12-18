#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyPermitAttackSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyPermitAttackSelect, ksys::act::ai::Ai)
public:
    explicit EnemyPermitAttackSelect(const InitArg& arg);
    ~EnemyPermitAttackSelect() override;

    bool isFailed() const override;
    bool isFinished() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const bool* mIsIgnoreEnemyMgr_s{};
};
KSYS_CHECK_SIZE_NX150(EnemyPermitAttackSelect, 0x40);

}  // namespace uking::ai
