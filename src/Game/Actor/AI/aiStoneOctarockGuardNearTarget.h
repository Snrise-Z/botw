#pragma once

#include "Game/Actor/AI/aiInvincibleNearTarget.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class StoneOctarockGuardNearTarget : public InvincibleNearTarget {
    SEAD_RTTI_OVERRIDE(StoneOctarockGuardNearTarget, InvincibleNearTarget)
public:
    explicit StoneOctarockGuardNearTarget(const InitArg& arg);
    ~StoneOctarockGuardNearTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void setInvincible(bool enable) override;
    bool shouldEndGuard(f32 distance) override;

    // static_param at offset 0xb0
    const int* mNoticeTerrorLevel_s{};
    /* 0xb8 */ bool mInvincible{};
};
KSYS_CHECK_SIZE_NX150(StoneOctarockGuardNearTarget, 0xc0);

}  // namespace uking::ai
