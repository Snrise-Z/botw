#pragma once

#include "Game/Actor/AI/aiIsPlayerPutWeaponOrRemoteBombSearchTargetFilter.h"
#include "Game/Actor/AI/aiLandHumEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class GuardHomePosNormal : public LandHumEnemyNormal {
    SEAD_RTTI_OVERRIDE(GuardHomePosNormal, LandHumEnemyNormal)
public:
    explicit GuardHomePosNormal(const InitArg& arg);
    ~GuardHomePosNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

    s32 getNoticeType(s32 index) override;
    s32 getNumNoticeTypes() override;
    void getNoticeResponse(NextState& out, s32 notice_type) override;
    bool findNoticeTarget(TargetInfo* target, NextState& next) override;
    virtual bool findNoticedTarget(TargetInfo* target, NextState& next);
    void setNoticeTarget(s32 notice_type, TargetInfo* target) override;
    void onNoticeTargetSet(s32 notice_type, TargetInfo* target) override;
    void changeToFindSuspiciousObjectChild(TargetInfo* target);
    void updateChildTarget() override;
    void getNextStateOnChildEnd(NextState& out) override;
    void getNextStateOnChildChangeable(NextState& out) override;
    void applyNextStateFlags(NextState& out) override;
    bool overrideNextState(NextState& out) override;
    bool isGivingUpOrLost() override;
    virtual bool isLinkInGroup(ksys::act::BaseProcLink* link);

    /// Searches the actor's awareness sources for the first one accepted by @a filter that can be
    /// reached, and fills @a target from it.
    bool findReachableNoticedTarget(ksys::act::AwarenessFilter* filter, TargetInfo* target);
    bool canReachNoticedTarget(ksys::act::AwarenessSource* source);

protected:
    /// Stores the actor's current position as the notice position.
    void recordActorPosAsNoticePos();

    // Link to the suspicious object the "不審物発見" child is tracking.
    /* 0x400 */ ksys::act::BaseProcLink mSuspiciousObjectLink;
    /// Position recorded when the suspicious object was noticed.
    /* 0x410 */ sead::Vector3f mNoticePos{};
};
KSYS_CHECK_SIZE_NX150(GuardHomePosNormal, 0x420);

}  // namespace uking::ai
