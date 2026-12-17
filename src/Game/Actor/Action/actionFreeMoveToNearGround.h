#pragma once

#include <math/seadVector.h>

#include "Game/Actor/Action/actionFreeMoveToTarget.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class FreeMoveToNearGround : public FreeMoveToTarget {
    SEAD_RTTI_OVERRIDE(FreeMoveToNearGround, FreeMoveToTarget)
public:
    explicit FreeMoveToNearGround(const InitArg& arg);
    ~FreeMoveToNearGround() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    bool initMove(ksys::phys::CharacterController* cc) override;
    f32 getMoveSpeed() override;
    void updateMoveSpeed(f32 move_speed, ksys::phys::CharacterController* cc) override;

    /// Finds the direction to move in so that the actor gets close to the ground it is touching.
    bool getGroundContactDir(sead::Vector3f* out);

    // static_param at offset 0xd0
    const float* mReduceSpeedRateWithWind_s{};
    // static_param at offset 0xd8
    const float* mWindVelocityLimit4Reduce_s{};
    /// Counts down while the actor is not touching the ground; when it ends the move fails.
    /* 0xe0 */ ksys::Timer mTimer{};
    /// Speed multiplier that is reduced as the wind blows harder.
    /* 0xec */ ksys::VFRValue mSpeedScale{};
    /* 0xf8 */ f32 mMoveSpeed{};
};
KSYS_CHECK_SIZE_NX150(FreeMoveToNearGround, 0x100);

}  // namespace uking::action
