#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/actMoveTriggerArray.h"
#include "Game/Actor/actPartsVacuumHelper.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class MultiVacuumBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(MultiVacuumBase, ksys::act::ai::Action)
public:
    explicit MultiVacuumBase(const InitArg& arg);
    ~MultiVacuumBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleAck_(const ksys::MessageAck& message) override;

    /// Values of #mState.
    enum class State : s32 {
        /// The start animation is playing.
        Start = 0,
        /// The parts actors are being pulled in.
        Vacuum = 1,
        /// The end animation is playing; the action finishes once it has ended.
        End = 2,
    };

    // static_param at offset 0x20
    const int* mTime_s{};
    // static_param at offset 0x28
    const int* mAddTimeVacuuming_s{};
    // static_param at offset 0x30
    const int* mAddTimeNearVacuuming_s{};
    // static_param at offset 0x38
    const int* mVacuumNum_s{};
    // static_param at offset 0x40
    const int* mChangeableTiming_s{};
    // static_param at offset 0x48
    const float* mEndDist_s{};
    // static_param at offset 0x50
    const float* mMaxDist_s{};
    // static_param at offset 0x58
    const float* mTargetAccRate_s{};
    // static_param at offset 0x60
    const float* mTargetSpeed_s{};
    // static_param at offset 0x68
    const float* mBaseWeight_s{};
    // static_param at offset 0x70
    const float* mVacuumAngle_s{};
    // static_param at offset 0x78
    const float* mNearDist_s{};
    // static_param at offset 0x80
    sead::SafeString mStartAS_s{};
    // static_param at offset 0x90
    sead::SafeString mLoopAS_s{};
    // static_param at offset 0xa0
    sead::SafeString mEndAS_s{};
    // static_param at offset 0xb0
    const sead::Vector3f* mVacuumPosOffset_s{};

    // 0xb8: the helper that pulls the parts actors in
    uking::act::PartsVacuumHelper mPartsVacuumHelper;
    // 0x118: the triggers that accelerate the pulled actors
    uking::act::MoveTriggerArray mMoveTriggerArray;
    // 0x148: key of the parts actor that is currently being pulled in
    sead::FixedSafeString<64> mPartsKey;
    // 0x1a0: number of parts actors that were found so far
    s32 mNumFoundParts{};
    // 0x1a4
    State mState{};
    // 0x1a8: time spent in the vacuum state
    ksys::Timer mTimer;
    // 0x1b4: whether *mAddTimeVacuuming_s has already been added to #mTime
    bool mAddedVacuumingTime{};
    // 0x1b5: whether *mAddTimeNearVacuuming_s has already been added to #mTime
    bool mAddedNearVacuumingTime{};
    // 0x1b8: time limit of the vacuum, starts at *mTime_s
    s32 mTime{};
};
KSYS_CHECK_SIZE_NX150(MultiVacuumBase, 0x1c0);

/// Pulls the actors of the action's parts actors towards it.
/// The body (0x71001ee31c) has not been decompiled yet; only its signature is known.
void calcPartsVacuum(MultiVacuumBase* action);

}  // namespace uking::action
