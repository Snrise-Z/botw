#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class DungeonCannonBallAutoDelete : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DungeonCannonBallAutoDelete, ksys::act::ai::Ai)
public:
    explicit DungeonCannonBallAutoDelete(const InitArg& arg);
    ~DungeonCannonBallAutoDelete() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    // static_param at offset 0x38
    const int* mTriggerVelocityKeepTime_s{};
    // static_param at offset 0x40
    const float* mTriggerVelocity_s{};

    ksys::Timer mTimer;  // 0x48
};
KSYS_CHECK_SIZE_NX150(DungeonCannonBallAutoDelete, 0x58);

}  // namespace uking::ai
