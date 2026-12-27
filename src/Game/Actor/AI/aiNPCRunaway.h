#pragma once

#include "Game/Actor/AI/aiNPCThreatUtils.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideChase.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {
class NPC;
}

namespace uking::ai {

class NPCRunaway : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NPCRunaway, ksys::act::ai::Ai)
public:
    explicit NPCRunaway(const InitArg& arg);
    ~NPCRunaway() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const float* mReleaseDistance_s{};
    // static_param at offset 0x40
    const float* mCorneredDistance_s{};
    // static_param at offset 0x48
    const float* mStandRateTime_s{};
    // static_param at offset 0x50
    const float* mStandingTime_s{};
    // dynamic_param at offset 0x58
    int* mTerrorLevel_d{};
    // dynamic_param at offset 0x60
    int* mTerrorLayer_d{};
    // dynamic_param at offset 0x68
    bool* mIsReturnFromDemo_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x78
    sead::Vector3f* mTargetVel_d{};

private:
    void changeToStandby();
    bool findEnemyThreat(ksys::act::BaseProcLink* out) const;
    bool checkSteepSlopeBelow(sead::Vector3f* normal) const;

    /* 0x080 */ act::NPC* mNPC = nullptr;
    /* 0x088 */ s32 mTolerantTime = 30;
    /* 0x08c */ bool mWasTargeted = false;
    /* 0x08d */ bool mEnemyReactionHandled = false;
    /* 0x090 */ ksys::Timer mFleeTimer;
    /* 0x09c */ ksys::Timer mStandbyTimer;
    /* 0x0a8 */ ksys::Timer mThankBalloonTimer;
    /* 0x0b4 */ ksys::Timer mCorneredTimer;
    /* 0x0c0 */ ksys::Timer mStandingTimer;
    /* 0x0cc */ ksys::Timer mStunTimer;
    /* 0x0d8 */ ksys::act::BaseProcLink mLinkedNpc;
    /* 0x0e8 */ npc_threat::TrackedLinks mEnemies;
    /* 0x188 */ action::MessageSenderHorseRideChase::Data mHorseFollow;
};
KSYS_CHECK_SIZE_NX150(NPCRunaway, 0x1e0);

}  // namespace uking::ai
