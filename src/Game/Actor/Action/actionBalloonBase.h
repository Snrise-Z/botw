#pragma once

#include <math/seadVector.h>
#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
namespace act {
class RopeBase;
}  // namespace act
namespace phys {
class RigidBody;
}  // namespace phys
}  // namespace ksys

namespace uking::action {

class BalloonBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BalloonBase, ksys::act::ai::Action)
public:
    explicit BalloonBase(const InitArg& arg);
    ~BalloonBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void setBaseHeight(f32 height);
    void setGravityFactor(f32 factor);
    void attachRope(ksys::act::Actor* hungActor, ksys::phys::RigidBody* hungBody,
                    const sead::Vector3f* offset, ksys::act::RopeBase* ropeActor);

    /// Returns the wind speed acting on the balloon.
    sead::Vector3f getWindSpeed() const;

    /// Returns whether the balloon has risen past the height it should break at.
    bool isAboveBreakHeightMaybe() const;

protected:
    void calc_() override;
    /// Returns whether the balloon should break (by rising too high or being defeated).
    virtual bool shouldBreak();
    /// Returns the wind speed acting on the balloon along the Y axis.
    virtual f32 getWindSpeedY();
    /// Moves the rise speed from @a current towards @a target at @a rate.
    virtual f32 chaseRiseSpeed(f32 current, f32 target, f32 rate);
    virtual void setupRopeContactLayers(ksys::phys::RigidBody* ropeBody,
                                        ksys::phys::RigidBody* hungBody,
                                        ksys::act::RopeBase* ropeActor) {}

    // 0x20: the rope actor that is attached to this balloon
    ksys::act::BaseProcLink mRopeActorLink;
    // static_param at offset 0x30
    const float* mUpLimitSpeed_s{};
    // static_param at offset 0x38
    const float* mMaxAccel_s{};
    // static_param at offset 0x40
    const float* mMassScale_s{};
    // static_param at offset 0x48
    const float* mHeightLimit_s{};
    // static_param at offset 0x50
    const float* mBreakTimer_s{};
    // static_param at offset 0x58
    const float* mWindAccScale_s{};
    // static_param at offset 0x60
    const float* mWindSpdScale_s{};
    // static_param at offset 0x68
    const float* mStayAccScale_s{};
    // static_param at offset 0x70
    const float* mReturnStrengthFactor_s{};
    // static_param at offset 0x78
    const float* mRemainsHeightLimit_s{};
    // static_param at offset 0x80
    const bool* mIsChaseInitHeight_s{};
    // static_param at offset 0x88
    const bool* mReturnToOriginalPos_s{};
    // aitree_variable at offset 0x90
    int* mBalloonHungActorBaseProcID_a{};
    // aitree_variable at offset 0x98
    bool* mIsFlyingBalloon_a{};

    // 0xa0: the balloon's mass
    f32 mMass{1.0f};
    // 0xa4: the height the balloon rises from
    f32 mBaseHeight{};
    // 0xa8
    f32 mRiseSpeed{};
    // 0xac
    f32 mScaleY{1.0f};
    // 0xb0
    f32 mRiseSpeedScale{1.0f};
    // 0xb4
    bool mRopeDetached{};
    // 0xb5: use mRemainsHeightLimit_s instead of mHeightLimit_s when checking the height
    bool mUsesRemainsHeightLimit{};
    // 0xb8: the actor this balloon is hanging from
    ksys::act::BaseProcLink mHungActorLink;
    // 0xc8: counts down to when the balloon should break.
    ActorTimer mBreakTimer;
    // 0xe0: the position to return to when ReturnToOriginalPos is enabled.
    sead::Vector3f mInitialPos = sead::Vector3f::zero;

private:
    void sendMessageToLinkedActor();
    void cutOffRope();
    void deleteRopeActor();
    void releaseHungActor();
};
KSYS_CHECK_SIZE_NX150(BalloonBase, 0xf0);

}  // namespace uking::action
