#pragma once

#include "Game/Actor/AI/aiGiantHeavyBodyContactCallback.h"
#include "Game/Actor/AI/aiGolemRootBase.h"
#include "Game/Actor/AI/aiMessageSenderDropOre.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

class GolemRoot : public GolemRootBase {
    SEAD_RTTI_OVERRIDE(GolemRoot, GolemRootBase)
public:
    explicit GolemRoot(const InitArg& arg);
    ~GolemRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

private:
    struct ClimbTracker {
        ksys::act::Actor* actor{};
        f32 lastClimbedTime{};
        f32* climbedTime{};
        const s32* climbFinishTime{};
        const f32* standContactHeight{};
    };
    KSYS_CHECK_SIZE_NX150(ClimbTracker, 0x28);

    class DamageCallback : public ksys::act::DamageCallback {
        SEAD_RTTI_OVERRIDE(DamageCallback, ksys::act::DamageCallback)
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;
    };
    KSYS_CHECK_SIZE_NX150(DamageCallback, 0x28);

    void deleteWeakPointPartsActor();

protected:
    // static_param at offset 0x310
    const int* mClimbFinishTime_s{};
    // static_param at offset 0x318
    const float* mStandContactHeight_s{};
    // static_param at offset 0x320
    const bool* mIsBreakContactTree_s{};
    // map_unit_param at offset 0x328
    sead::SafeString mGolemWeakPointLocation_m{};
    // map_unit_param at offset 0x338
    sead::SafeString mGolemSleepType_m{};
    // map_unit_param at offset 0x348
    sead::SafeString mGolemWeakPointActor_m{};
    // aitree_variable at offset 0x358
    float* mGolemClimbedTime_a{};

private:
    /* 0x360 */ ClimbTracker mClimbTracker;
    /* 0x388 */ MessageSenderDropOre mDropOreSender;
    /* 0x3a0 */ GiantHeavyBodyContactCallback mBodyContact;
    /* 0x3b0 */ DamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(GolemRoot, 0x3d8);

}  // namespace uking::ai
