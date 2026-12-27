#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {
class NavSearchControl;
}

namespace uking::ai {

class NavMoveTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NavMoveTarget, ksys::act::ai::Ai)
public:
    explicit NavMoveTarget(const InitArg& arg);
    ~NavMoveTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

    virtual sead::Vector3f* getTargetPos();
    virtual void copyTargetPos(sead::Vector3f* out);
    /// Returns whether there is an unobstructed nav mesh line of sight from the actor to the
    /// target position.
    virtual bool isTargetReachable();
    /// Returns whether there is a nav mesh line of sight from the actor to the target position
    /// when the actor's search radius is taken into account.
    virtual bool canReachTargetOnNavMeshMaybe();

protected:
    void calc_() override;

    void resetVibrateCheckers();
    void updateVibrateChecker();
    bool isVibrateDetected();
    /// Returns whether the actor is close enough to the target position to attack it.
    bool isTargetWithinReach();
    bool isTargetStillValid();
    bool trySetGoalToClosestNavMeshPos();
    bool getFoundPathPos(sead::Vector3f* out) const;
    void changeToLookAround();
    void changeToGoStraight();
    void selectMoveChild();
    void changeToJumpChild();

    u8 _38[0x8];
    // aitree_variable at offset 0x40
    void* mRefPosVibrateCheckerForAI_a{};
    // aitree_variable at offset 0x48
    void* mRefVelRotVibrateCheckerforAI_a{};
    // 0x50..0x31f, fields only used by NavMoveTarget (not decompiled yet)
    u8 _50[0x2d0];
    // static_param at offset 0x320
    const int* mWeaponIdx_s{};
    // static_param at offset 0x328
    const float* mReachTargetArea_s{};
    // static_param at offset 0x330
    const float* mRepathTime_s{};
    // static_param at offset 0x338
    const float* mTooFarDist_s{};
    // static_param at offset 0x340
    const bool* mUseCharacterRadius_s{};
    // static_param at offset 0x348
    const int* mVibrateCheckTime_s{};
    // static_param at offset 0x350
    const int* mRotVibrateCheckTime_s{};
    // static_param at offset 0x358
    const bool* mIsLastLineReachCheck_s{};
    // dynamic_param at offset 0x360
    sead::Vector3f* mTargetPos_d{};
    // 0x368
    uking::act::NavSearchControl* mSearchControl{};
    /// Counts down the time until the path is searched again.
    // 0x370
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
};

KSYS_CHECK_SIZE_NX150(NavMoveTarget, 0x380);

}  // namespace uking::ai
