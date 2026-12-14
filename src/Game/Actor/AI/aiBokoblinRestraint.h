#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class BokoblinRestraint : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BokoblinRestraint, ksys::act::ai::Ai)
public:
    explicit BokoblinRestraint(const InitArg& arg);
    ~BokoblinRestraint() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    /// Updates the timer tracking how long the enemy target has been inside the front cone.
    /// @return whether the timer has run out.
    bool updateTargetInConeTimer();
    /// Switches to the "投石" (throw stone) child that throws the rock weapon created on enter.
    void changeToThrowStone();

    friend void createRockWeaponAndIntimidate(BokoblinRestraint* ai);
    friend bool updateRockWeaponCreation(BokoblinRestraint* ai);

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    // static_param at offset 0x40
    const float* mBaseDist_s{};
    // static_param at offset 0x48
    const float* mLostVMin_s{};
    // static_param at offset 0x50
    const float* mLostVMax_s{};
    // static_param at offset 0x58
    const int* mLostTimer_s{};
    // static_param at offset 0x60
    const float* mLostRange_s{};
    // 0x68
    ksys::act::BaseProcHandle mProcHandle;
    // 0x78
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
    // 0x84
    bool mIsNonStalBokoblinOrPart1Present{true};
};
KSYS_CHECK_SIZE_NX150(BokoblinRestraint, 0x88);

}  // namespace uking::ai
