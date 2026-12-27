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
    void calc_() override;

    void changeToMoveAwayChild();
    void calcNearestPosOnCircle(sead::Vector3f* pos);

    /// Moves to the next position on the circle, choosing a new direction unless @a keep_dir is
    /// set.
    void moveToNextCirclePos(bool keep_dir);

    // static_param at offset 0x38
    const int* mDirection_s{};
    // static_param at offset 0x40
    const float* mRadius_s{};
    // static_param at offset 0x48
    const float* mRadiusMargin_s{};
    // static_param at offset 0x50
    const float* mSpeed_s{};
    /// The angle of the actor's current position on the circle.
    // 0x58
    f32 mAngle{};
    /// The direction the actor travels around the circle in: 1 or -1.
    // 0x5c
    f32 mDirectionSign{1.0f};
};

}  // namespace uking::ai
