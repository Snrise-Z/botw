#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::act {
class AttackInfo;
}  // namespace uking::act

namespace uking::action {

class PriestBossBeamMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(PriestBossBeamMove, ksys::act::ai::Action)
public:
    explicit PriestBossBeamMove(const InitArg& arg);
    ~PriestBossBeamMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mAtMinDamage_s{};
    // static_param at offset 0x28
    const int* mShieldDamage_s{};
    // static_param at offset 0x30
    const int* mContactWaitFrame_s{};
    // static_param at offset 0x38
    const float* mReflectDeccel_s{};
    // map_unit_param at offset 0x40
    const int* mAttackPower_m{};
    // map_unit_param at offset 0x48
    const int* mAttackPowerForPlayer_m{};
    // map_unit_param at offset 0x50
    const sead::Vector3f* mPosOffset_m{};

private:
    void reflectTowardsOwner(const act::AttackInfo* info);
    void deflectRandomly(const act::AttackInfo* info);
    void warpBodiesAndStop(const sead::Vector3f& position);
    void redirectBodies(const act::AttackInfo* info);

    sead::Vector3f mOwnerPos;
    sead::Vector3f mMoveDir{sead::Vector3f::ez};
    sead::Matrix34f mStartMtx;
    sead::Vector3f mContactPos{sead::Vector3f::zero};
    f32 mSphereRadius = 0.5f;
    f32 mSpeed = 0.0f;
    s32 mContactWaitFrames = 0;
    ksys::phys::RigidBody* mMainBody = nullptr;
    ksys::phys::RigidBody* mAtkBody = nullptr;
    ksys::phys::RigidBody* mExplodeBody = nullptr;
    bool mHadAttackInfo = false;
    bool mIsDeflected = false;
    bool mIsReflected = false;
    bool mHasContact = false;
    mutable bool mExplodeBodyStopped = false;
};
KSYS_CHECK_SIZE_NX150(PriestBossBeamMove, 0xd8);

}  // namespace uking::action
