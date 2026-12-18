#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DemoEnemyReset : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DemoEnemyReset, ksys::act::ai::Action)
public:
    explicit DemoEnemyReset(const InitArg& arg);
    ~DemoEnemyReset() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Set while the action has to skip the first calc after it was entered.
    bool mWaitOneFrame = true;  // 0x1c
};
KSYS_CHECK_SIZE_NX150(DemoEnemyReset, 0x20);

}  // namespace uking::action
