#pragma once

#include <prim/seadDelegate.h>

#include "Game/Actor/Action/actionEnemyRigidBodyDieBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::action {

class EnemyRigidBodySpinDie : public EnemyRigidBodyDieBase {
    SEAD_RTTI_OVERRIDE(EnemyRigidBodySpinDie, EnemyRigidBodyDieBase)
public:
    explicit EnemyRigidBodySpinDie(const InitArg& arg);
    ~EnemyRigidBodySpinDie() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Matches rigid bodies that the spin-dying enemy collides with when it falls to the ground.
    class RigidBodyFilter
        : public sead::IDelegate2R<ksys::phys::RigidBody*, ksys::phys::RigidBody*, bool> {
    public:
        bool invoke(ksys::phys::RigidBody* body, ksys::phys::RigidBody* candidate) override;
    };

    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    const float* mRiseSpeed_s{};
    // static_param at offset 0x38
    const float* mRotSpeed_s{};
    // static_param at offset 0x40
    const bool* mIsFinishedByBgHit_s{};
    // static_param at offset 0x48
    sead::SafeString mASName_s{};
};

}  // namespace uking::action
