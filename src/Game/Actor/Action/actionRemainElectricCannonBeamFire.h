#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBodyFromShape;
}

namespace uking::action {

class RemainElectricCannonBeamFire : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(RemainElectricCannonBeamFire, ksys::act::ai::Action)
public:
    explicit RemainElectricCannonBeamFire(const InitArg& arg);
    ~RemainElectricCannonBeamFire() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /// Orients the beam effects so that they point from the actor towards `pos` and moves them.
    /// `is_updating` is false when the beam first appears on entering and true when calc_ moves it
    /// to its next position; the attack body is only set up while entering.
    void updateBeamEffects(const sead::Vector3f& pos, bool is_updating);
    /// Looks up the "BeamAtk" body in the actor's "Atk" body group and arms its attack sensor.
    void setupBeamAttackBody();

    // static_param at offset 0x20
    const int* mAtkDamage_s{};
    // static_param at offset 0x28
    const int* mMinDamage_s{};
    // dynamic_param at offset 0x30
    bool* mIsProtected_d{};
    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x40
    sead::Vector3f* mSafePos_d{};
    /// Seconds left until the beam moves on to its next position.
    /* 0x48 */ f32 mTimer{};
    /// The body that actually damages whatever the beam passes through.
    /* 0x50 */ ksys::phys::RigidBodyFromShape* mBeamAtkBody{};
    /// How many times the beam has been moved already.
    /* 0x58 */ s32 mCounter{};
};
KSYS_CHECK_SIZE_NX150(RemainElectricCannonBeamFire, 0x60);

}  // namespace uking::action
