#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

class LumberjackFallenTree : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LumberjackFallenTree, ksys::act::ai::Ai)
public:
    /// Cancels the damage of hits that are not already being ignored.
    class DamageCallbackA : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x28
        LumberjackFallenTree* mOwner{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallbackA, 0x30);

    /// Records where the trunk was hit and cancels the damage unless the hit has damage flag 4.
    class DamageCallbackB : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x28
        LumberjackFallenTree* mOwner{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallbackB, 0x30);

    explicit LumberjackFallenTree(const InitArg& arg);
    ~LumberjackFallenTree() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Records @a pos, a position in world space, as the place where the trunk was hit in the
    /// actor's local space.
    void calcTrunkHitPos(const sead::Vector3f& pos);

    /* 0x38 */ DamageCallbackA mDamageCallbackA;
    /* 0x68 */ DamageCallbackB mDamageCallbackB;
    // static_param at offset 0x98
    const float* mToLogAngVel_s{};
    // static_param at offset 0xa0
    const float* mMaxCheckAng_s{};
    // static_param at offset 0xa8
    const float* mCheckDis_s{};
    // static_param at offset 0xb0
    const float* mCheckHeightRate_s{};
    // static_param at offset 0xb8
    const float* mTerrorRegistAng_s{};
    // static_param at offset 0xc0
    const float* mTerrorUnregistTimelimit_s{};
    // static_param at offset 0xc8
    const float* mNoiseLevel_s{};
    // static_param at offset 0xd0
    const bool* mIsCheckHeight_s{};
    // static_param at offset 0xd8
    const sead::Vector3f* mTerrorOffsetPos4Falling_s{};
    // aitree_variable at offset 0xe0
    int* mLumberjackType_a{};
    // aitree_variable at offset 0xe8
    sead::Vector3f* mForceSetDropPos_a{};
    // aitree_variable at offset 0xf0
    sead::Vector3f* mMoveDirection_a{};
};

}  // namespace uking::ai
