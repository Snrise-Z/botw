#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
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
    sead::Vector3f mBoneAnchorPos{};
    // 0x5c
    sead::Vector3f mLocalOffset{};
    // 0x68
    sead::Matrix33f mRotationMtx{};
    // 0x8c
    f32 mCurrentRotSpeed = 0.0f;
    // 0x90
    uking::act::BoneRotationHandle mBoneRotationHandle;
};
KSYS_CHECK_SIZE_NX150(TurnGiantAttack, 0x128);

}  // namespace uking::action
