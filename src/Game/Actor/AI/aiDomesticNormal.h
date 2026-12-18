#pragma once

#include <limits>
#include "Game/Actor/AI/aiPreyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DomesticNormal : public PreyNormal {
    SEAD_RTTI_OVERRIDE(DomesticNormal, PreyNormal)
public:
    explicit DomesticNormal(const InitArg& arg);
    ~DomesticNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    friend bool getAngleToChargingPlayerBodyHit(DomesticNormal* ai, f32* out_angle);

    void calc_() override;

    /// Updates mRail from the animal's rail name (or the map object's rails as a fallback) and
    /// stores the next point to walk towards in mRailTargetPos. Returns true.
    bool findRailTargetPos();
    /// Changes to the "return" child, walking back to the rail target position.
    void changeToReturnChild();
    /// Returns whether the current child is one of the reaction children.
    virtual bool isInReactionChild();

    static constexpr f32 cNaN = std::numeric_limits<f32>::quiet_NaN();

    // static_param at offset 0x340
    const int* mWaitFramesAfterRunMax_s{};
    // static_param at offset 0x348
    const int* mNumFailPathHomeFadeout_s{};
    // static_param at offset 0x350
    const float* mDistUntilReturnToHomePos_s{};
    // static_param at offset 0x358
    const float* mWaitFramesAfterRunMin_s{};
    // static_param at offset 0x360
    const float* mStaggerVelocityThreshold_s{};
    // static_param at offset 0x368
    const float* mDistHomePosFadeout_s{};
    // aitree_variable at offset 0x370
    sead::SafeString* mDomesticAnimalRailName_a{};

    /// The rail the animal walks along.
    /* 0x378 */ ksys::map::Rail* mRail{};
    /// Position on the rail the animal is heading towards.
    /* 0x380 */ sead::Vector3f mRailTargetPos = sead::Vector3f(cNaN, cNaN, cNaN);
    /// Counts down the wait frames after a run; see mWaitFramesAfterRunMin_s/Max_s.
    /* 0x38c */ ksys::Timer mWaitTimer{0.0f, 0.0f};
    /// Number of times the animal failed to return home.
    /* 0x398 */ s8 mReturnChildFailCount{};
    /// Whether the rail target position has been computed at least once.
    /* 0x399 */ bool mRailTargetPosInitialized{};
};
KSYS_CHECK_SIZE_NX150(DomesticNormal, 0x3a0);

}  // namespace uking::ai
