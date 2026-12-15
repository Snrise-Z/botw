#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::ai {

class BigCannon : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BigCannon, ksys::act::ai::Ai)
public:
    explicit BigCannon(const InitArg& arg);
    ~BigCannon() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

    void shootCannonBall();
    virtual void launchCannonBall(ksys::act::Actor* actor, const sead::Vector3f& velocity);
    virtual void setLaunchedBallTargetPos(ksys::act::Actor* target, ksys::act::Actor* ball) {}
    virtual void setLaunchedBallCannonSpot(ksys::act::Actor* ball) {}

protected:
    // static_param at offset 0x38
    const float* mRotRadAccel_s{};
    // static_param at offset 0x40
    const float* mRotBrake_s{};
    // static_param at offset 0x48
    const float* mShotCannonBallScale_s{};
    // static_param at offset 0x50
    const bool* mIsDrawDebug_s{};
    // static_param at offset 0x58
    const bool* mIsUseShotNodeAngle_s{};
    // static_param at offset 0x60
    sead::SafeString mActName_s{};
    // static_param at offset 0x70
    sead::SafeString mShotNodeName_s{};
    // static_param at offset 0x80
    const sead::Vector3f* mOffset_s{};
    // map_unit_param at offset 0x88
    const float* mTiltAngle_m{};
    // map_unit_param at offset 0x90
    const float* mTiltAngularSpeed_m{};
    // map_unit_param at offset 0x98
    const float* mAngle_m{};
    // map_unit_param at offset 0xa0
    const float* mSpeed_m{};
    // map_unit_param at offset 0xa8
    sead::SafeString mActorName_m{};

    /* 0xb8 */ ksys::act::BaseProcHandle mBallHandle;
    /* 0xc8 */ void* _c8{};
    /* 0xd0 */ u32 _d0{};
    /* 0xd8 */ void* _d8{};
    /* 0xe0 */ u32 _e0{};
    /* 0xe4 */ u32 _e4;
    /* 0xe8 */ sead::Vector3f _e8{};
    /* 0xf4 */ s32 mDamageState{-1};
    /* 0xf8 */ f32 _f8{};
    /* 0xfc */ f32 _fc{};
    /* 0x100 */ f32 _100{};
    /* 0x104 */ f32 _104{};
    /// Whether the loaded cannon ball is ready to be fired.
    /* 0x108 */ bool mIsShotReady{};
    /// Whether the cannon ball actor has been created and loaded.
    /* 0x109 */ bool mIsBallLoaded{};
    /* 0x10a */ bool _10a{};
    /* 0x10b */ bool _10b{};
    /* 0x10c */ sead::Vector3f _10c{};
    /* 0x118 */ sead::Vector3f _118{};
    /* 0x124 */ f32 _124{};
    /* 0x128 */ f32 _128{};
    /* 0x12c */ bool _12c{};
};
KSYS_CHECK_SIZE_NX150(BigCannon, 0x130);

}  // namespace uking::ai
