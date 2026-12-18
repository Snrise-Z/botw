#pragma once

#include "Game/Actor/Action/actionPriestBossCloneFastWarp.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class PriestBossShadowCloneVanish : public PriestBossCloneFastWarp {
    SEAD_RTTI_OVERRIDE(PriestBossShadowCloneVanish, PriestBossCloneFastWarp)
public:
    explicit PriestBossShadowCloneVanish(const InitArg& arg);
    ~PriestBossShadowCloneVanish() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x28
    const float* mDelayFrames_s{};
    // 0x30: counts the delay down before the clone vanishes
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
};

}  // namespace uking::action
