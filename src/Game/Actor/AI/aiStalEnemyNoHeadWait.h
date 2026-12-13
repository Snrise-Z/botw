#pragma once

#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class StalEnemyNoHeadWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(StalEnemyNoHeadWait, ksys::act::ai::Ai)
public:
    explicit StalEnemyNoHeadWait(const InitArg& arg);
    ~StalEnemyNoHeadWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void changeToSurvivorPresent();
    void updateSurvivorPresentChild();

    // static_param at offset 0x38
    const float* mRebootDistance_s{};
    // static_param at offset 0x40
    const float* mRebootTimer_s{};
    // dynamic_param at offset 0x48
    bool* mIsExistLivingHead_d{};
    // dynamic_param at offset 0x50
    bool* mIsExistActiveActor_d{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    // 0x60
    ActorTimer mTimer;
};
KSYS_CHECK_SIZE_NX150(StalEnemyNoHeadWait, 0x78);

}  // namespace uking::ai
