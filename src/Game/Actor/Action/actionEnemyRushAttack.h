#pragma once

#include "Game/Actor/Action/actionRandomMoveAction.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace ksys::phys {
class NavMeshCharacter;
}

namespace uking::action {

class EnemyRushAttack : public RandomMoveAction {
    SEAD_RTTI_OVERRIDE(EnemyRushAttack, RandomMoveAction)
public:
    explicit EnemyRushAttack(const InitArg& arg);
    ~EnemyRushAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    s32 collectTargetPosCandidates(TargetPosCandidateList* list,
                                   ksys::phys::NavMeshCharacter* nav_mesh) override;
    /// Recomputes the rush target position if the target moved or the current one is no longer
    /// reachable. When @a force is set the position is recomputed even if it is still valid.
    bool updateTargetPosMaybe(bool force);
    /// Looks for a reachable position around @a dir at the given @a distance, rotating the
    /// direction by a random angle within +/- @a angle.
    bool findRandomReachableTargetPos(f32 distance, f32 angle, const sead::Vector3f& dir);

    // static_param at offset 0x38
    const int* mUpdateTargetPosInterval_s{};
    // static_param at offset 0x40
    const float* mSpeed_s{};
    // static_param at offset 0x48
    const float* mDisableUpdateTargetRadius_s{};
    // static_param at offset 0x50
    const float* mGoalDistanceTolerance_s{};
    // static_param at offset 0x58
    const float* mMovePredictionRate_s{};
    // static_param at offset 0x60
    sead::SafeString mASKeyName_s{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
    // 0x78
    uking::act::IgnoreSmallHitDamageCallback mDamageCallback;
    // 0xa0
    sead::Vector3f mSelfPos = sead::Vector3f::zero;
    // 0xac
    sead::Vector3f mCandidatePos = sead::Vector3f::zero;
    // 0xb8
    sead::Vector3f mTargetPos;
    // 0xc4
    bool mTargetPosValid = true;
    // 0xc8
    f32 mSavedSpeed{};
    // 0xcc
    ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(EnemyRushAttack, 0xd8);

}  // namespace uking::action
