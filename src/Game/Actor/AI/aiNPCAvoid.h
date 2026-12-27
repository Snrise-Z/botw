#pragma once

#include "Game/Actor/AI/aiNPCThreatUtils.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideChase.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class NPCAvoid : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NPCAvoid, ksys::act::ai::Ai)
public:
    explicit NPCAvoid(const InitArg& arg);
    ~NPCAvoid() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

protected:
    // static_param at offset 0x38
    const int* mTargetTerrorLevel_s{};
    // static_param at offset 0x40
    const int* mReleaseCrouchTime_s{};
    // dynamic_param at offset 0x48
    int* mTerrorLevel_d{};
    // dynamic_param at offset 0x50
    int* mTerrorLayer_d{};
    // dynamic_param at offset 0x58
    bool* mIsReturnFromDemo_d{};
    // dynamic_param at offset 0x60
    bool* mIsNeedUnEquipWeapon_d{};
    // dynamic_param at offset 0x68
    bool* mIsSitting_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x78
    sead::Vector3f* mTargetVel_d{};
    // dynamic_param at offset 0x80
    ksys::act::BaseProcLink* mTerrorEmitter_d{};

    /* 0x088 */ ksys::Timer mAlertTimer;
    /* 0x094 */ ksys::Timer mDiveTimer;
    /* 0x0a0 */ ksys::Timer mReleaseCrouchTimer;
    /* 0x0ac */ ksys::Timer mAvoidTimer;
    /* 0x0b8 */ action::MessageSenderHorseRideChase::Data mHorseFollow;
    /* 0x110 */ npc_threat::TrackedLinks mTrackedLinks;
};
KSYS_CHECK_SIZE_NX150(NPCAvoid, 0x1b0);

}  // namespace uking::ai
