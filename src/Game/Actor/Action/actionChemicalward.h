#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionStopBase.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class Chemicalward : public StopBase {
    SEAD_RTTI_OVERRIDE(Chemicalward, StopBase)
public:
    explicit Chemicalward(const InitArg& arg);
    ~Chemicalward() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x30
    const int* mWeaponIdx_s{};
    // static_param at offset 0x38
    const int* mNodeAxisIdx_s{};
    // static_param at offset 0x40
    const int* mStableTime_s{};
    // static_param at offset 0x48
    const int* mKeepTime_s{};
    // static_param at offset 0x50
    const int* mTiredTime_s{};
    // static_param at offset 0x58
    const float* mTiredRadius_s{};
    // static_param at offset 0x60
    const float* mTiredAngle_s{};
    // static_param at offset 0x68
    const float* mVoltage_s{};
    // static_param at offset 0x70
    sead::SafeString mNodeName_s{};
    // dynamic_param at offset 0x80
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x88
    ksys::act::BaseProcLink* mTargetActor_d{};

private:
    enum class Phase : s32 { Inactive = -1, Burnward, Wait };

    /* 0x090 */ ksys::act::BoneHandle mBoneHandle;
    /* 0x138 */ gsys::BoneAccessKey mBoneKey;
    /* 0x13c */ sead::Matrix34f mBoneTransform;
    /* 0x16c */ Phase mPhase = Phase::Inactive;
    /* 0x170 */ f32 mStableTimer{};
    /* 0x174 */ f32 mKeepTimer{};
    /* 0x178 */ f32 mTiredTimer{};
    /* 0x17c */ f32 mRotationAngle{};
};
KSYS_CHECK_SIZE_NX150(Chemicalward, 0x180);

}  // namespace uking::action
