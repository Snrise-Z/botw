#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class DragonTurn : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DragonTurn, ksys::act::ai::Ai)
public:
    explicit DragonTurn(const InitArg& arg);
    ~DragonTurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void changeToMoveChild();
    /// Writes the movement target; returns true when a temporary turn point is needed.
    bool calcMoveTarget(sead::Vector3f* target, const sead::Vector3f& front);

    // static_param at offset 0x38
    const float* mSpeed_s{};
    // static_param at offset 0x40
    const float* mAvoidStartDistance_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetVec_d{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};

    /* 0x58 */ f32 mTargetBlend{};
    /* 0x5c */ f32 mSpeedBlend{};
    /* 0x60 */ f32 mInitialSpeed{};
    /* 0x64 */ sead::Vector3f mAvoidanceDirection = sead::Vector3f::ex;
    /* 0x70 */ f32 mAvoidanceWeight{};
    /* 0x74 */ f32 mAvoidDistance = -1.0f;
    /* 0x78 */ sead::Vector3f mTurnTarget = sead::Vector3f::zero;
    /* 0x84 */ f32 mTurnTimer{};
};
KSYS_CHECK_SIZE_NX150(DragonTurn, 0x88);

}  // namespace uking::ai
