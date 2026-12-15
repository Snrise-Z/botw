#pragma once

#include "Game/Actor/actBoneRotationHandle.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class TurnGiantAttack : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TurnGiantAttack, ksys::act::ai::Action)
public:
    explicit TurnGiantAttack(const InitArg& arg);
    ~TurnGiantAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mRotSpeed_s{};
    // static_param at offset 0x28
    const float* mStopSpeedRatio_s{};
    // static_param at offset 0x30
    const float* mStopRotSpeedRatio_s{};
    // static_param at offset 0x38
    sead::SafeString mRotBaseBoneName_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};

    // 0x50
    u8 _50[0x8c - 0x50];
    // 0x8c
    u32 _8c{};
    // 0x90
    uking::act::BoneRotationHandle mRotBaseBoneHandle;
};

}  // namespace uking::action
