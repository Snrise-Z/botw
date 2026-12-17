#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Root AI of the treasure boxes that can start out buried in the ground. While the box is
/// underground it digs itself out along its up axis and then switches to the on-ground child.
class TreasureBoxRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TreasureBoxRoot, ksys::act::ai::Ai)
public:
    explicit TreasureBoxRoot(const InitArg& arg);
    ~TreasureBoxRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void loadParams_() override;

protected:
    void enter_init();
    void changeToUndergroundChild();

    /// Casts a ray from the actor's position offset along its up axis, in the direction of that
    /// axis. @a offset and @a scale come from the InGround/OnGround static params.
    bool raycastGroundAlongUpAxis(sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                                  bool is_in_ground, f32 offset, f32 scale);

    // static_param at offset 0x38
    const float* mInGroundOffsetY_s{};
    // static_param at offset 0x40
    const float* mInGroundScale_s{};
    // static_param at offset 0x48
    const float* mOnGroundOffsetY_s{};
    // static_param at offset 0x50
    const float* mOnGroundScale_s{};
    // static_param at offset 0x58
    const float* mJumpPower_s{};
    // static_param at offset 0x60
    const bool* mDebugDraw_s{};
    // map_unit_param at offset 0x68
    const bool* mIsInGround_m{};
    // map_unit_param at offset 0x70
    const bool* mEnableRevival_m{};
    /// Whether the "DigOut" effect has already been emitted for the current dig-out.
    /* 0x78 */ bool mDigOutEffectPlayed{};
    /// Whether the box is on the ground (as opposed to still buried).
    /* 0x79 */ bool mIsOnGround{};
    /// Whether the ground material was applied to the model.
    /* 0x7a */ bool mIsGroundMaterialApplied{};
};
KSYS_CHECK_SIZE_NX150(TreasureBoxRoot, 0x80);

}  // namespace uking::ai
