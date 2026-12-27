#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace ksys::phys {
class PolytopeRigidBody;
class PolytopeShape;
}  // namespace ksys::phys

namespace uking::ai {

class LumberjackTree : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LumberjackTree, ksys::act::ai::Ai)
public:
    /// Cancels the damage unless the hit comes from the side of the tree and is not one of the
    /// damage types the tree handles itself.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x28
        LumberjackTree* mOwner{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallback, 0x30);

    explicit LumberjackTree(const InitArg& arg);
    ~LumberjackTree() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // FIXME: remove this
    u8 _38[0x8];
    /* 0x40 */ DamageCallback mDamageCallback;
    // FIXME: remove this
    u8 _70[0x1e0];
    // static_param at offset 0x250
    const float* mFallInterval_s{};
    // static_param at offset 0x258
    const float* mFellImpRate_s{};
    // static_param at offset 0x260
    const float* mFellRotRate_s{};
    // static_param at offset 0x268
    const float* mCutOffsetLower_s{};
    // static_param at offset 0x270
    const float* mCutOffsetUpper_s{};
    // static_param at offset 0x278
    const float* mAlphaLower_s{};
    // static_param at offset 0x280
    const float* mAlphaSpeed_s{};
    // map_unit_param at offset 0x288
    const float* mCutRate_m{};
    // map_unit_param at offset 0x290
    const float* mAngleY_m{};
    // map_unit_param at offset 0x298
    sead::SafeString mDropTable_m{};
    // aitree_variable at offset 0x2a8
    int* mLumberjackType_a{};
    // aitree_variable at offset 0x2b0
    sead::Vector3f* mForceSetDropPos_a{};
    // aitree_variable at offset 0x2b8
    sead::Vector3f* mMoveDirection_a{};

private:
    void cutRigidBodyAtHeightAndRescaleMass(bool keep_upper);
    bool flattenPolytopeShapeAtCutHeight(ksys::phys::PolytopeShape* shape, bool keep_upper,
                                         f32* min_y, f32* max_y);
    bool flattenPolytopeBodyAtCutHeight(ksys::phys::PolytopeRigidBody* body, bool keep_upper,
                                        f32* min_y, f32* max_y);
};

}  // namespace uking::ai
