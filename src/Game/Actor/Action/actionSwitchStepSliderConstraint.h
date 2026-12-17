#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class RigidBody;
class SliderCs;
class StaticCompoundRigidBodyGroup;
}  // namespace ksys::phys

namespace xlink2 {
class Event;
}  // namespace xlink2

namespace uking::action {

class SwitchStepSliderConstraint : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SwitchStepSliderConstraint, ksys::act::ai::Action)
public:
    explicit SwitchStepSliderConstraint(const InitArg& arg);
    ~SwitchStepSliderConstraint() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Updates the switch's state; @a dist is the distance between the slider body and the
    /// switch threshold, so a value of zero means the slider has reached the threshold.
    virtual void updateSwitchState(f32 dist);
    /// Moves the slider body: @a impulse is applied while the body is free to slide, while
    /// @a pos is where the body is placed when it is pushed by the button.
    virtual void applyButtonMotion(ksys::phys::RigidBody* body, const sead::Vector3f& impulse,
                                   const sead::Vector3f& pos);
    /// Plays the AS that matches the switch's current state.
    virtual void playInitialAS();

protected:
    void calc_() override;

    /// Plays the "on" AS (OnASName).
    void playASFromFirstParam();
    /// Plays the "off" AS (OffASName).
    void playASFromSecondParam();

    // 0x20
    /// The slider constraint object; ksys::phys::SliderCs has not been decompiled yet.
    ksys::phys::SliderCs* mSliderCs{};
    // static_param at offset 0x28
    const int* mTargetIdx_s{};
    // static_param at offset 0x30
    const int* mSeqBankIdx_s{};
    // static_param at offset 0x38
    const float* mImpulse_s{};
    // static_param at offset 0x40
    const float* mMinLimit_s{};
    // static_param at offset 0x48
    const float* mMaxLimit_s{};
    // static_param at offset 0x50
    const float* mSwTh_s{};
    // static_param at offset 0x58
    const float* mFriction_s{};
    // static_param at offset 0x60
    const bool* mIsIgnoreSame_s{};
    // static_param at offset 0x68
    sead::SafeString mOnASName_s{};
    // static_param at offset 0x78
    sead::SafeString mOffASName_s{};
    // 0x88
    /// Position of the slider body at the upper limit.
    sead::Vector3f mMaxLimitPos = sead::Vector3f::zero;
    // 0x94
    /// Position of the slider body at the lower limit.
    sead::Vector3f mMinLimitPos = sead::Vector3f::zero;
    // 0xa0
    /// Travel range of the slider, i.e. the difference between the two limits.
    f32 mRange{};
    // 0xa8
    /// Debounces the switch state changes.
    ActorTimer mTimer{mActor, 0.0f, 0.0f};
    // 0xc0
    /// The "moving" sound that plays while the slider moves; null while it is not playing.
    xlink2::Event* mMovingSound{};
    // 0xc8
    /// Create id of the "moving" sound that is currently playing.
    u32 mMovingSoundCreateId{};
    // 0xcc: never read or written by any of this class's functions.
    u8 _cc[0x4];
    // 0xd0
    /// Slider position in the previous frame, used to work out the sound's speed.
    f32 mPrevPos{};
    // 0xd8
    /// The actor's field body group, refreshed by init_ and applyParams.
    ksys::phys::StaticCompoundRigidBodyGroup* mFieldBodyGroup{};
    // 0xe0
    /// True while the switch is on.
    bool mIsOn{};
    // 0xe1
    /// True while the actor's basic signal link is active. Only SwitchStepSliderConstraintOnce
    /// uses it; the subclass has no members of its own (both classes are 0xe8 bytes).
    bool mIsLinkedBasicSig;
};
KSYS_CHECK_SIZE_NX150(SwitchStepSliderConstraint, 0xe8);

}  // namespace uking::action
