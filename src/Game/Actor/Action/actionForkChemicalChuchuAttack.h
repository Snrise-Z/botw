#pragma once

#include "Game/Actor/Action/actionForkNoWeaponAttackAllTime.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"

namespace uking::action {

class ForkChemicalChuchuAttack : public ForkNoWeaponAttackAllTime {
    SEAD_RTTI_OVERRIDE(ForkChemicalChuchuAttack, ForkNoWeaponAttackAllTime)
public:
    explicit ForkChemicalChuchuAttack(const InitArg& arg);
    ~ForkChemicalChuchuAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Emits the chemical attack effect and places it (with the attack radius) on the physics
    /// body, or on the actor when the body is missing.
    /// The original keeps this out of line, so prevent the compiler from folding it into calc_.
    [[gnu::noinline]] void updateAttackSphereAndEffect();

    enum class State {
        /// Waiting to start (transitioned to WaitLanding on the first tick).
        Start = 0,
        /// Waiting for the actor to land.
        WaitLanding = 1,
        /// Landed; the sphere is active and the attack timer is counting down.
        Landing = 2,
        /// The attack is over.
        Done = 3,
    };

    // static_param at offset 0xc0
    const int* mLandAtkTime_s{};
    // static_param at offset 0xc8
    const float* mLandAtkRadius_s{};
    // 0xd0
    ksys::phys::SphereRigidBody* mBody{};
    // 0xd8
    f32 mTimer{};
    // 0xdc
    f32 mRadius{1.0f};
    // 0xe0
    State mState{State::Start};
    // 0xe8
    eft::Effect mEffect;
};
KSYS_CHECK_SIZE_NX150(ForkChemicalChuchuAttack, 0x108);

}  // namespace uking::action
