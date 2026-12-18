#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::action {
class DungeonRotateBase;
}

namespace uking::ai {

class DungeonRotateTagWaterChemical : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DungeonRotateTagWaterChemical, ksys::act::ai::Ai)
public:
    explicit DungeonRotateTagWaterChemical(const InitArg& arg);
    ~DungeonRotateTagWaterChemical() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// The direction the dungeon object currently rotates in.
    enum class RotateDir : s8 {
        /// The object is rotated clockwise, i.e. with a positive angular velocity.
        Clockwise = 0,
        /// The object is rotated counter-clockwise, i.e. with a negative angular velocity.
        CounterClockwise = 1,
        /// No direction; the object is waiting for the water element to be applied again.
        None = -1,
    };

    void calc_() override;

    /// Returns the dungeon rotate action that the AI is currently running, or null if the current
    /// child is not one.
    action::DungeonRotateBase* getCurrentRotateAction() const;
    /// The angular velocity of the current dungeon rotate action; zero if there is none.
    f32 getCurrentAngVel() const;

    /// Switches to the child that rotates the object clockwise, at the given angular velocity and
    /// angular acceleration.
    void changeToClockwiseChild(f32 ang_vel, f32 ang_accel);
    /// Switches to the child that rotates the object counter-clockwise.
    void changeToCounterClockwiseChild(f32 ang_vel, f32 ang_accel);
    /// Switches to the child that slows the rotation down.
    void changeToDecelerateChild(f32 ang_vel, f32 ang_accel);

    // static_param at offset 0x38
    const float* mSlowDownRotRadAccel_s{};
    // static_param at offset 0x40
    const float* mSlowDownTimer_s{};
    // static_param at offset 0x48
    const float* mRotRadAccel_s{};
    // static_param at offset 0x50
    const float* mReverseDotTh_s{};
    /// The direction the object currently rotates in.
    RotateDir mRotateDir = RotateDir::None;  // 0x58
    /// Time accumulated while the water element is not applied, compared against SlowDownTimer.
    f32 mSlowDownTime{};  // 0x5c
};
KSYS_CHECK_SIZE_NX150(DungeonRotateTagWaterChemical, 0x60);

}  // namespace uking::ai
