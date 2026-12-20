#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace gsys {
class Model;
}

namespace uking::ai {

class SandwormAttackMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SandwormAttackMove, ksys::act::ai::Ai)
public:
    explicit SandwormAttackMove(const InitArg& arg);
    ~SandwormAttackMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    /// Receives damage and checks whether it hit the configured bone within the damage angle.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        explicit DamageCallback(gsys::Model* model) : mModel(model) {}
        ~DamageCallback() override;
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x28
        gsys::Model* mModel;
        // 0x30
        gsys::BoneAccessKeyEx mBoneAccessKey;
        // 0x68
        f32 mDamageAngle{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallback, 0x70);

    /// Moves the actor to the secession distance along its front and changes to the leave child.
    void changeToLeaveChild();

    // static_param at offset 0x38
    const float* mSecessionDist_s{};
    // static_param at offset 0x40
    const float* mAttackAngle_s{};
    // static_param at offset 0x48
    const float* mDamageAngle_s{};
    // static_param at offset 0x50
    const float* mLostDist_s{};
    // static_param at offset 0x58
    sead::SafeString mDamageBaseNode_s{};
    // dynamic_param at offset 0x68
    sead::Vector3f* mTargetPos_d{};

    // 0x70
    DamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SandwormAttackMove, 0xe0);

}  // namespace uking::ai
