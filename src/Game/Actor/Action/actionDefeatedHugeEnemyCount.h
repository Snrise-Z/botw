#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DefeatedHugeEnemyCount : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DefeatedHugeEnemyCount, ksys::act::ai::Action)
public:
    explicit DefeatedHugeEnemyCount(const InitArg& arg);
    ~DefeatedHugeEnemyCount() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mEnemyType_d{};
    /* 0x28 */ bool mIsFirstCalc{};
};
KSYS_CHECK_SIZE_NX150(DefeatedHugeEnemyCount, 0x30);

}  // namespace uking::action
