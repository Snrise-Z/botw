#pragma once

#include "Game/Actor/Action/actionGuardianActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GuardianMoveToTarget : public GuardianActionBase {
    SEAD_RTTI_OVERRIDE(GuardianMoveToTarget, GuardianActionBase)
public:
    explicit GuardianMoveToTarget(const InitArg& arg);
    ~GuardianMoveToTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void calcMoveDir(uking::act::Guardian::MoveCtl* move, uking::act::Guardian* guardian) override;

protected:
    void calc_() override;

    // static_param at offset 0x28
    const float* mSpeed_s{};
    // 0x30
    f32 mTimer{};
};
KSYS_CHECK_SIZE_NX150(GuardianMoveToTarget, 0x38);

}  // namespace uking::action
