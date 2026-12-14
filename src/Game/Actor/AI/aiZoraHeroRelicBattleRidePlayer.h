#pragma once

#include "Game/Actor/AI/aiMessageReceiverTargetNotice.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class ZoraHeroRelicBattleRidePlayer : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ZoraHeroRelicBattleRidePlayer, ksys::act::ai::Ai)
public:
    explicit ZoraHeroRelicBattleRidePlayer(const InitArg& arg);
    ~ZoraHeroRelicBattleRidePlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Switches to the "待機" (wait) child, standing at a position ahead of the actor.
    void changeToWaitChildAtForwardPos();
    /// Switches to the "遺物に向かう" (head to the relic) child.
    void changeToHeadToRelicChild();
    /// Replaces the candidate target link with `target` if that actor is closer than the
    /// current candidate and the way to it is clear.
    void updateCandidateTargetIfCloser(ksys::act::BaseProcLink* target);

    friend void adoptPendingTargetIfGroundLineClear(ZoraHeroRelicBattleRidePlayer* ai);
    friend void enterZoraHeroRelicCirclingState(ZoraHeroRelicBattleRidePlayer* ai);
    friend bool isGroundLineToPosClear(ZoraHeroRelicBattleRidePlayer* ai,
                                       const sead::Vector3f& pos);

    // aitree_variable at offset 0x38
    void* mZoraHeroShowMsgUnit_a{};
    // 0x40: the target reported by a target notice, not adopted yet
    ksys::act::BaseProcLink mCandidateTargetLink;
    // 0x50: the current target
    ksys::act::BaseProcLink mTargetLink;
    // 0x60: a target that will be adopted once the way to it is clear
    ksys::act::BaseProcLink mPendingTargetLink;
    // 0x70
    MessageReceiverTargetNotice mTargetNotice;
    // 0xb8 (unused: only zero-initialized by the constructor)
    u32 _b8{};
    // 0xbc (unused: layout only; no code in the binary accesses it)
    u32 _bc;
    // 0xc0: set when a jump was requested; consumed by calc_()
    bool mJumpRequested{};
};
KSYS_CHECK_SIZE_NX150(ZoraHeroRelicBattleRidePlayer, 0xc8);

}  // namespace uking::ai
