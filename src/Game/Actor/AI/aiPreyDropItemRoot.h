#pragma once

#include "Game/Actor/AI/aiPreyRoot.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class PreyDropItemRoot : public PreyRoot {
    SEAD_RTTI_OVERRIDE(PreyDropItemRoot, PreyRoot)
public:
    explicit PreyDropItemRoot(const InitArg& arg);
    ~PreyDropItemRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void updateStateTransition() override;
    void changeToReaction() override;

    // static_param at offset 0x208
    const int* mMaxDropCount_s{};
    // static_param at offset 0x210
    const float* mForceDeleteInterval_s{};
    // static_param at offset 0x218
    const sead::Vector3f* mInitialVelocity_s{};
    /* 0x220 */ ksys::Timer mForceDeleteTimer{};
    /* 0x22c */ bool mDropOnDamage{};
    /* 0x230 */ s32 mDropCount{};
};
KSYS_CHECK_SIZE_NX150(PreyDropItemRoot, 0x238);

/// Selects the CreateDamaged drop table for this root's actor (0x71004fae28).
void applyCreateDamagedDropTable(PreyDropItemRoot* root);

}  // namespace uking::ai
