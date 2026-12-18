#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {
class WolfLink;
}

namespace uking::ai {

class WolfLinkRushAttack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WolfLinkRushAttack, ksys::act::ai::Ai)
public:
    explicit WolfLinkRushAttack(const InitArg& arg);
    ~WolfLinkRushAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Computes where the actor should rush to and stores the position in @ref mRushPos.
    /// @returns whether a usable position was found; when the path is blocked the hit position is
    /// accepted even if it is closer to the actor than the target only if @a force is set
    // Kept out of line like in the original binaries: both enter_ and calc_ call it.
    [[gnu::noinline]] bool calcRushTargetPos(bool force);

    // static_param at offset 0x38
    const float* mAttackPosOffsetLength_s{};
    // static_param at offset 0x40
    const float* mAllowUpdateTimerLength_s{};
    // static_param at offset 0x48
    const bool* mCheckSafeGround_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // 0x58
    uking::act::WolfLink* mWolfLink{};
    /// While it has not run out, the rush target position is recalculated on every update.
    // 0x60
    ksys::Timer mAllowUpdateTimer;
    // 0x6c
    sead::Vector3f mRushPos;
};
KSYS_CHECK_SIZE_NX150(WolfLinkRushAttack, 0x78);

}  // namespace uking::ai
