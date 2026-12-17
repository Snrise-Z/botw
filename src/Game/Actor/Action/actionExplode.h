#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace ksys::phys {
class SphereRigidBody;
}

namespace uking::act {
class AtkSensor;
}

namespace uking::action {

class Explode : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(Explode, ksys::act::ai::Action)
public:
    explicit Explode(const InitArg& arg);
    ~Explode() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual ksys::phys::SphereRigidBody* findExplodeBody();
    virtual void setupExplodeBody();
    virtual void setExplodeAttackParams(uking::act::AtkSensor* sensor);

    int getAttackAttr();

    // static_param at offset 0x20
    const int* mSizeUpTime_s{};
    // static_param at offset 0x28
    const int* mExplodeTime_s{};
    // static_param at offset 0x30
    const int* mAttackIntensity_s{};
    // static_param at offset 0x38
    const bool* mUseDefaultEffect_s{};
    // static_param at offset 0x40
    const bool* mIsDelete_s{};
    // static_param at offset 0x48
    const bool* mIsDamageGuarantee_s{};
    // static_param at offset 0x50
    const bool* mIsVanish_s{};

    /// The attack sensor body whose radius is animated by calc_().
    /* 0x58 */ ksys::phys::SphereRigidBody* mAtkBody{};
    /// The attack sensor whose parameters are configured by setExplodeAttackParams().
    /* 0x60 */ uking::act::AtkSensor* mAtkSensor{};
    /* 0x68 */ ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
    /// Radius the attack sensor body grows back to while the size-up timer runs.
    /* 0x74 */ f32 mTargetRadius{};
    /* 0x78 */ f32 mCurrentRadius{};
    /// How much the radius grows per second.
    /* 0x7c */ f32 mRadiusRate{};
};
KSYS_CHECK_SIZE_NX150(Explode, 0x80);

}  // namespace uking::action
