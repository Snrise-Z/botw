#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::map {
class Rail;
}  // namespace ksys::map

namespace uking::ai {

/// An object that moves back and forth along a rail, waiting at each rail point.
class RailMoveObject : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RailMoveObject, ksys::act::ai::Ai)
public:
    explicit RailMoveObject(const InitArg& arg);
    ~RailMoveObject() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    bool reenter_(ksys::act::ai::ActionBase* other, bool x) override;
    void leave_() override;
    void loadParams_() override;
    void applyParams() override;

    /// Returns the actor's first rail.
    virtual ksys::map::Rail* getRail();
    /// Adds the actor's attack body to the physics world and copies the actor's attack parameters
    /// onto the attack sensor.
    virtual void activateAtkBody();
    /// Moves the actor's attack body to the actor.
    virtual void updateAtkBodyTransform();
    /// Switches to the stop child action, passing the position and the wait time of the rail point.
    virtual void changeToStop();
    /// Switches to the move child action, passing the current and the target position on the rail.
    virtual void changeToMove();

protected:
    void calc_() override;

    /// Advances the target point to the next rail point in the direction of travel, reversing the
    /// direction (or wrapping around to the first point of a closed rail) at the end of the rail.
    void advanceTargetPoint();
    /// Recomputes the current rail progress from the actor's position.
    void updateCurrentPointPosFromActorPos();

    // static_param at offset 0x38
    sead::SafeString mASKeyName_On_s{};
    // static_param at offset 0x48
    sead::SafeString mASKeyName_Off_s{};
    // map_unit_param at offset 0x58
    const float* mRailMoveSpeed_m{};

    // 0x60
    ksys::map::Rail* mRail = nullptr;
    // 0x68
    s32 mNumPoints = 0;
    // 0x6c
    f32 mCurPos = 0.0f;
    // 0x70
    f32 mTargetPos = 0.0f;
    /// Direction of travel along the rail: 0 towards increasing progress, 1 towards decreasing
    /// progress; 0xff means that no direction has been set yet.
    // 0x74
    u8 mDir = 0xff;
};
KSYS_CHECK_SIZE_NX150(RailMoveObject, 0x78);

}  // namespace uking::ai
