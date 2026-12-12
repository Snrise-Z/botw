#pragma once

#include "Game/Actor/AI/aiRegistedActorUnit.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyFortressMgrTag : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyFortressMgrTag, ksys::act::ai::Ai)
public:
    explicit EnemyFortressMgrTag(const InitArg& arg);
    ~EnemyFortressMgrTag() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool handleAck_(const ksys::MessageAck& ack) override;

    // static_param at offset 0x38
    const int* mCheckInterval_s{};
    // static_param at offset 0x40
    const float* mChangePer_s{};
    // aitree_variable at offset 0x48
    void* mRegistedActorUnit_a{};
    // 0x50: the actors registered with this fortress' AI, published to the AI tree so that
    // the other AIs of the fortress can look them up.
    RegistedActorUnit mRegistedActorUnit;
    // 0x438
    f32 mTimer{};
    // 0x43c
    s32 mCheckInterval{};
    // 0x440
    s32 mChangePer{};
    // 0x444
    bool mShouldTalk{};
    // 0x448
    s32 mState{-1};
};
KSYS_CHECK_SIZE_NX150(EnemyFortressMgrTag, 0x450);

}  // namespace uking::ai
