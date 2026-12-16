#pragma once

#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace ksys::phys {
class SphereRigidBody;
}

namespace uking::action {

class BombExplode : public ActionEx {
    SEAD_RTTI_OVERRIDE(BombExplode, ActionEx)
public:
    explicit BombExplode(const InitArg& arg);
    ~BombExplode() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // 0x1c
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
    // static_param at offset 0x28
    const int* mSizeUpTime_s{};
    // static_param at offset 0x30
    const int* mExplodeTime_s{};
    // static_param at offset 0x38
    const float* mShockPower_s{};
    // static_param at offset 0x40
    const bool* mUseDefaultEffect_s{};
    /// The attack sensor body whose radius this action animates.
    ksys::phys::SphereRigidBody* mAtkBody{};  // 0x48
    /// The radius the attack sensor body had before this action started; the body grows back to
    /// this radius while the size-up timer runs.
    f32 mTargetRadius{};   // 0x50
    f32 mCurrentRadius{};  // 0x54
    /// How much the radius grows per second.
    f32 mRadiusRate{};  // 0x58
};
KSYS_CHECK_SIZE_NX150(BombExplode, 0x60);

}  // namespace uking::action
