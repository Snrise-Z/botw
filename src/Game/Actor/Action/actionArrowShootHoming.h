#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/Action/actionArrowShootMove.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ArrowShootHoming : public ArrowShootMove {
    SEAD_RTTI_OVERRIDE(ArrowShootHoming, ArrowShootMove)
public:
    explicit ArrowShootHoming(const InitArg& arg);
    ~ArrowShootHoming() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;
    void calcAimDir(sead::Vector3f* out) override;

private:
    /// Returns whether the arrow is owned by a player who is riding a moving mount.
    bool isTargetRidingPlayerMoving() const;

    enum class State : s32 {
        /// The arrow is homing towards the target.
        Homing = 0,
        /// Homing was abandoned; the aim direction is kept as it was.
        Abandoned = 1,
    };

    // static_param at offset 0x150
    const float* mSubAngMax_s{};
    // static_param at offset 0x158
    const float* mHomingRate_s{};
    // static_param at offset 0x160
    const float* mNearDist_s{};
    // dynamic_param at offset 0x168
    ksys::act::BaseProcLink* mTargetActor_d{};
    // dynamic_param at offset 0x170
    sead::Vector3f* mHomingTargetPos_d{};

    // 0x178: the direction the arrow is homing in; steered towards the target while homing
    sead::Vector3f mHomingAimDir{0.0f, 0.0f, 0.0f};
    /// 0x184: the homing target position in the target actor's local space (as it was when the
    /// action was entered); multiplying this matrix with the target actor's current matrix gives
    /// the position the arrow should home in on.
    // The elements are listed explicitly because sead::Matrix34f has no zeroing default
    // constructor.
    sead::Matrix34f mHomingTargetMtx{0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                                     0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    // 0x1b4
    State mState = State::Homing;
};
KSYS_CHECK_SIZE_NX150(ArrowShootHoming, 0x1b8);

}  // namespace uking::action
