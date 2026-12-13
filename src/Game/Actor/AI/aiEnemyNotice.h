#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyNotice : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNotice, ksys::act::ai::Ai)
public:
    explicit EnemyNotice(const InitArg& arg);

    bool isFailed() const override;
    bool isFinished() const override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    void changeToChaseChild();

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    // static_param at offset 0x40
    const float* mTurnStartAngle_s{};
};
KSYS_CHECK_SIZE_NX150(EnemyNotice, 0x48);

}  // namespace uking::ai
