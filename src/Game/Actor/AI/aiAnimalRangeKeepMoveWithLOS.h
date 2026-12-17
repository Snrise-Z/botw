#pragma once

#include <limits>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::act {
class WolfLink;
}

namespace uking::ai {

class AnimalRangeKeepMoveWithLOS : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AnimalRangeKeepMoveWithLOS, ksys::act::ai::Ai)
public:
    explicit AnimalRangeKeepMoveWithLOS(const InitArg& arg);
    ~AnimalRangeKeepMoveWithLOS() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    /// Switches to the child that searches for a path to the target.
    void changeToPathSearchChild();
    /// Switches to the child that walks straight towards the target.
    void changeToApproach();
    /// Checks whether the nav move failed and, if it did, restricts the current target.
    /// @returns whether the nav mesh is still available for handling the child result
    bool handleNavMoveFailed();
    /// Handles the result reported by the path search child.
    void handlePathSearchResult();
    /// Reacts to the nav mesh state while a path search child is running.
    void updateChildByPathSearchResult();
    /// Switches to the child that leaves the target, or back to the normal action.
    void changeToLeaveOrNormalAction();

    // static_param at offset 0x38
    const int* mFindPathBeginTimer_s{};
    // static_param at offset 0x40
    const int* mNoPathTimer_s{};
    // static_param at offset 0x48
    const float* mCloseStartDist_s{};
    // static_param at offset 0x50
    const float* mCloseEndDist_s{};
    // static_param at offset 0x58
    const float* mLeaveStartDist_s{};
    // static_param at offset 0x60
    const float* mLeaveEndDist_s{};
    // static_param at offset 0x68
    const float* mBattleEndDist_s{};
    // static_param at offset 0x70
    const float* mDistFailOnUnreachablePath_s{};

    /// Counts down while no path has been found; reset to a random value in
    /// [@a mNoPathTimerMin, @a mNoPathTimerMax] when the target is restricted or a path search is
    /// still running.
    // 0x78
    f32 mNoPathTimer{};
    // 0x7c
    s32 mNoPathTimerMin{};
    // 0x80
    s32 mNoPathTimerMax{};
    /// Delays the start of a path search; reset to a random value in
    /// [@a mFindPathBeginTimerMin, @a mFindPathBeginTimerMax] while the target is restricted or
    /// reachable.
    // 0x84
    f32 mFindPathBeginTimer{};
    // 0x88
    s32 mFindPathBeginTimerMin{};
    // 0x8c
    s32 mFindPathBeginTimerMax{};
    // 0x90
    sead::Vector3f mTargetPos{std::numeric_limits<f32>::quiet_NaN(),
                              std::numeric_limits<f32>::quiet_NaN(),
                              std::numeric_limits<f32>::quiet_NaN()};
    // 0xa0
    uking::act::WolfLink* mWolfLink{};
    // 0xa8
    f32 mTargetDistanceSq{};
    /// Set while the current target must not be attacked for a while.
    // 0xac
    bool mIsTargetRestricted{};
    /// Set while the current target is reachable according to Wolf Link's flags.
    // 0xad
    bool mTargetReachable{};
};
KSYS_CHECK_SIZE_NX150(AnimalRangeKeepMoveWithLOS, 0xb0);

}  // namespace uking::ai
