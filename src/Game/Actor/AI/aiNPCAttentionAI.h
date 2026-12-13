#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class NPCAttentionAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NPCAttentionAI, ksys::act::ai::Ai)
public:
    explicit NPCAttentionAI(const InitArg& arg);
    ~NPCAttentionAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void loadParams_() override;

    virtual void changeToAttention();
    void changeToTurnToFace();

protected:
    // static_param at offset 0x38
    const int* mDurationTime_s{};
    // 0x40 (unused: zero-initialized, never loaded or read)
    void* _40{};
    // static_param at offset 0x48
    const float* mTurnAngleDiff_s{};
    // static_param at offset 0x50
    const bool* mIsUseSight_s{};
    // 0x58 (unused: zero-initialized, never loaded or read)
    void* _58{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    // 0x68
    ksys::Timer mTimer;
    // 0x74
    f32 mAngle{};
};
KSYS_CHECK_SIZE_NX150(NPCAttentionAI, 0x78);

}  // namespace uking::ai
