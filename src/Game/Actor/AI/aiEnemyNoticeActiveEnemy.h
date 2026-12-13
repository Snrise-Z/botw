#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyNoticeActiveEnemy : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNoticeActiveEnemy, ksys::act::ai::Ai)
public:
    explicit EnemyNoticeActiveEnemy(const InitArg& arg);
    ~EnemyNoticeActiveEnemy() override;

    bool isFinished() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    virtual void updateLookAt();

protected:
    void changeToNoticeChild();
    void changeToActChild();

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x40
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x48
    f32 mNoticeTime{};
    // 0x4c
    s32 mNoticeTimeMin{};
    // 0x50
    s32 mNoticeTimeMax{};
    // 0x54
    f32 mTimer{};
};
KSYS_CHECK_SIZE_NX150(EnemyNoticeActiveEnemy, 0x58);

}  // namespace uking::ai
