#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyNoticeLimit : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNoticeLimit, ksys::act::ai::Ai)
public:
    explicit EnemyNoticeLimit(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;

protected:
    // static_param at offset 0x38
    const int* mOverNum_s{};
};
KSYS_CHECK_SIZE_NX150(EnemyNoticeLimit, 0x40);

}  // namespace uking::ai
