#pragma once

#include "Game/Actor/System/actAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class MasterSwordBase100EnemyRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(MasterSwordBase100EnemyRoot, ksys::act::ai::Ai)
public:
    explicit MasterSwordBase100EnemyRoot(const InitArg& arg);
    ~MasterSwordBase100EnemyRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mKillAttentionWaitFrame_s{};
    /* 0x40 */ uking::act::AttentionBinder mAttentionBinder;
    /// Number of frames spent waiting with all attention clients disabled.
    /* 0x80 */ f32 mAttentionWaitFrame{};
};
KSYS_CHECK_SIZE_NX150(MasterSwordBase100EnemyRoot, 0x88);

}  // namespace uking::ai
