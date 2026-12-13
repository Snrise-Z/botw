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
    // offset 0x40
    void* _40{};
    // static_param at offset 0x48
    const float* mTurnAngleDiff_s{};
    // static_param at offset 0x50
    const bool* mIsUseSight_s{};
    // offset 0x58
    void* _58{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    // offset 0x68
    ksys::Timer mTimer;
    // offset 0x74
    f32 mAngle{};
};

}  // namespace uking::ai
