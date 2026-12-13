#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CircleMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(CircleMove, ksys::act::ai::Ai)
public:
    explicit CircleMove(const InitArg& arg);
    ~CircleMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// @returns the center of the circle the actor is moving around.
    virtual void getCenterPos(sead::Vector3f* pos) = 0;
    /// Changes to the "移動" (move) child, making it move to the given position.
    virtual void changeToMoveChild(sead::Vector3f* pos);
    /// Updates the current child's dynamic target position.
    virtual void updateChildTargetPos(sead::Vector3f* pos);
    /// @returns the current radius of the circle.
    virtual f32 getCircleRadius();
    /// Computes a position on the circle at the given angle and radius.
    virtual void calcCirclePos(f32 angle, f32 radius, sead::Vector3f* pos);

protected:
    // static_param at offset 0x38
    const int* mDirection_s{};
    // static_param at offset 0x40
    const float* mRadius_s{};
    // static_param at offset 0x48
    const float* mRadiusMargin_s{};
    // static_param at offset 0x50
    const float* mSpeed_s{};
    // 0x58
    f32 _58{};
    // 0x5c
    f32 _5c{1.0f};
};

}  // namespace uking::ai
