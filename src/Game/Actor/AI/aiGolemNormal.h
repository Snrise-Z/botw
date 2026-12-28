#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GolemNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(GolemNormal, EnemyNormal)
public:
    explicit GolemNormal(const InitArg& arg);
    ~GolemNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void calc_() override;
    void changeToInitialState() override;
    void changeToWait() override;
    void changeToGiveUp() override;
    void getNoticeResponse(NextState& out, s32 index) override;
    s32 getNoticeType(s32 index) override;
    s32 getNumNoticeTypes() override;
    bool isWaiting() override;
    bool findNoticeTarget(TargetInfo* target, NextState& next) override;
    void setNoticeTarget(s32 notice_type, TargetInfo* target) override;
    void onNoticeTargetSet(s32 notice_type, TargetInfo* target) override;
};
KSYS_CHECK_SIZE_NX150(GolemNormal, 0x3d0);

}  // namespace uking::ai
