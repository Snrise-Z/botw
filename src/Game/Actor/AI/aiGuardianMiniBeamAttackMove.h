#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class GuardianMiniBeamAttackMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GuardianMiniBeamAttackMove, ksys::act::ai::Ai)
public:
    explicit GuardianMiniBeamAttackMove(const InitArg& arg);
    ~GuardianMiniBeamAttackMove() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isChangeable() const override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /// Resets the move/attack timers, spawns the beam actor and switches to the "移動" child.
    void initBeamAnglesAndChangeToMoveChild();
    void updateNeckAngle();
    /// Advances the attack timer and returns whether the spawned actor is ready to be launched.
    bool updateAttackActorAndCheckReady();
    void launchAttackActor();
    void requestCreateAttackActor();

    // static_param at offset 0x38
    const int* mMoveTime_s{};
    // static_param at offset 0x40
    const int* mAttackInterval_s{};
    // static_param at offset 0x48
    const float* mBeamSpeed_s{};
    // static_param at offset 0x50
    sead::SafeString mBaseNode_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    // static_param at offset 0x68
    const float* mTargetDistOffset_s{};
    // 0x70
    ksys::Timer mMoveTimer{0.0f, 0.0f, -1.0f};
    // 0x7c
    ksys::Timer mAttackTimer{0.0f, 0.0f, -1.0f};
    // 0x88
    ksys::act::BaseProcHandle mAttackActorHandle{};
    // 0x98
    f32 mNeckAngle{};
};
KSYS_CHECK_SIZE_NX150(GuardianMiniBeamAttackMove, 0xa0);

}  // namespace uking::ai
