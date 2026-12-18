#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class LandHumEnemyNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(LandHumEnemyNormal, EnemyNormal)
public:
    explicit LandHumEnemyNormal(const InitArg& arg);
    ~LandHumEnemyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

    bool findTerrorSource(TargetInfo* target, NextState& next) override;
    bool findNoticeTarget(TargetInfo* target, NextState& next) override;
    void setNoticeTarget(s32 notice_type, TargetInfo* target) override;
    void onNoticeTargetSet(s32 notice_type, TargetInfo* target) override;
    void updateChildTarget() override;
    void getNextStateOnChildEnd(NextState& out) override;
    void getNextStateOnChildChangeable(NextState& out) override;
    void getNoticeResponse(NextState& out, s32 notice_type) override;
    void getNoticeResponseOnChildEnd(NextState& out, s32 notice_type) override;
    s32 getNoticeType(s32 index) override;
    s32 getNumNoticeTypes() override;

protected:
    void changeToDangerAvoidChild(TargetInfo* target);
    void changeToFloatingObjectFoundChild(TargetInfo* target);

    // static_param at offset 0x3d0
    const float* mTerrorIgnoreDist_s{};
    // static_param at offset 0x3d8
    const float* mExplosivesSearchDist_s{};
    // static_param at offset 0x3e0
    const float* mExplosivesSearchSpeed_s{};
    // static_param at offset 0x3e8
    const float* mExplosivesSearchAng_s{};
    // 0x3f0
    ksys::act::BaseProcLink mNoticeTargetLink;
};
KSYS_CHECK_SIZE_NX150(LandHumEnemyNormal, 0x400);

}  // namespace uking::ai
