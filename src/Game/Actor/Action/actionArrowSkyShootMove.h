#pragma once

#include "Game/Actor/Action/actionArrowShootMove.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class ArrowSkyShootMove : public ArrowShootMove {
    SEAD_RTTI_OVERRIDE(ArrowSkyShootMove, ArrowShootMove)
public:
    explicit ArrowSkyShootMove(const InitArg& arg);
    ~ArrowSkyShootMove() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void updateMove() override;
    bool checkHit(sead::Vector3f* hit_pos, bool* is_hit, bool* hit_ground,
                  sead::Vector3f* out_velocity) override;
    bool shouldStartFall() override;

    /// Casts a ray from @a start towards @a end and writes the hit position to @a hit_pos.
    bool raycastGround(sead::Vector3f* hit_pos, const sead::Vector3f& start, sead::Vector3f end);

    // static_param at offset 0x150
    const int* mInterval_s{};
    // static_param at offset 0x158
    const float* mSkyShootDist_s{};
    // dynamic_param at offset 0x160
    ksys::act::BaseProcLink* mTargetActor_d{};
    // dynamic_param at offset 0x168
    sead::Vector3f* mPosOffset_d{};

    // 0x170: -1 until enter_, 0 while moving, 1 while falling, 3 when the base behaviour runs
    s8 mState{-1};
    // 0x171: alignment padding to the timer below.
    u8 _171[3];
    // 0x174
    ksys::Timer mTimer{0.0f, 0.0f};
    // 0x180: the position the arrow last raycast or fell towards
    sead::Vector3f mGroundPos{0.0f, 0.0f, 0.0f};
    // 0x18c: alignment padding to the class size.
    u8 _18c[4];
};
KSYS_CHECK_SIZE_NX150(ArrowSkyShootMove, 0x190);

}  // namespace uking::action
