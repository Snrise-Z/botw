#pragma once

#include "Game/Actor/Action/actionGuardianActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GuardianMoveToPosition : public GuardianActionBase {
    SEAD_RTTI_OVERRIDE(GuardianMoveToPosition, GuardianActionBase)
public:
    explicit GuardianMoveToPosition(const InitArg& arg);
    ~GuardianMoveToPosition() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void calcMoveDir(uking::act::Guardian::MoveCtl* move, uking::act::Guardian* guardian) override;

protected:
    void calc_() override;

    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    const bool* mDecelerate_s{};
    // dynamic_param at offset 0x38
    sead::Vector3f* mDynTargetPos_d{};
    // dynamic_param at offset 0x40
    sead::Vector3f* mDynStartPos_d{};
    // 0x48
    f32 mTimer{};

private:
    /// Steers the Guardian straight towards the dynamic target position instead of along a nav
    /// mesh path.
    void calcMoveDirToTargetPos(uking::act::Guardian::MoveCtl* move);
    /// Steers the Guardian along the path the nav mesh character has searched for.
    void calcMoveDirFromNavPath(uking::act::Guardian::MoveCtl* move,
                                uking::act::Guardian* guardian);
};
KSYS_CHECK_SIZE_NX150(GuardianMoveToPosition, 0x50);

}  // namespace uking::action
