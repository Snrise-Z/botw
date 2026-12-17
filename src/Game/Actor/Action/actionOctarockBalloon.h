#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionBalloonRopeBase.h"
#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class OctarockBalloon : public BalloonRopeBase {
    SEAD_RTTI_OVERRIDE(OctarockBalloon, BalloonRopeBase)
public:
    explicit OctarockBalloon(const InitArg& arg);
    ~OctarockBalloon() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool shouldBreak() override;

    /// Replaces the actor's main body with the body named "SwapBody" so that the balloon's
    /// physics can be swapped out when it breaks.
    void swapMainBody();

    enum class State : s32 {
        /// Not entered yet, or the state has not been decided.
        None = 0,
        /// The start animation is playing and the balloon is growing to its target scale.
        Start = 1,
        /// The balloon is floating normally.
        Float = 2,
        /// The sign animation is playing before the balloon breaks.
        Sign = 3,
    };

    // static_param at offset 0x138
    const float* mTargetScale_s{};
    // static_param at offset 0x140
    const float* mStartSignTimer_s{};
    // static_param at offset 0x148
    sead::SafeString mStartASName_s{};
    // static_param at offset 0x158
    sead::SafeString mSignASName_s{};
    // 0x168: counts down to when the sign animation should play
    ActorTimer mSignTimer;
    // 0x180: radius of the balloon's sphere body
    f32 mRadius{-1.0f};
    // 0x184: offset of the balloon's sphere body from the actor
    sead::Vector3f mTranslate{0.0f, 0.0f, 0.0f};
    // 0x190
    State mState{};
};
KSYS_CHECK_SIZE_NX150(OctarockBalloon, 0x198);

}  // namespace uking::action
