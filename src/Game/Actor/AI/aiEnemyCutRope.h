#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyCutRope : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyCutRope, ksys::act::ai::Ai)
public:
    explicit EnemyCutRope(const InitArg& arg);
    ~EnemyCutRope() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns whether the rope's hung point is close enough and inside the cut angle cone.
    bool isRopeWithinCutRange();
    void changeToCut();
    void changeToSpin();
    void changeToApproachChild();

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mCutDist_s{};
    // static_param at offset 0x48
    const float* mCutAngle_s{};
    // static_param at offset 0x50
    const bool* mCutFlyAttack_s{};
    // dynamic_param at offset 0x58
    ksys::act::BaseProcLink* mTargetActor_d{};
    // dynamic_param at offset 0x60
    ksys::MesTransceiverId* mCommanderID_d{};
    /// Number of cut attempts left; the AI fails when it has been spent.
    // 0x68
    int mCutCount = 3;
};

KSYS_CHECK_SIZE_NX150(EnemyCutRope, 0x70);

}  // namespace uking::ai
