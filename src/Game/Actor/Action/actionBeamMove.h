#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BeamMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BeamMove, ksys::act::ai::Action)
public:
    explicit BeamMove(const InitArg& arg);
    ~BeamMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Sets the movement direction and the speed of the beam from the actor's properties.
    virtual void initMoveDirAndSpeed();

    // static_param at offset 0x20
    const int* mAtMinDamage_s{};
    // static_param at offset 0x28
    const int* mShieldDamage_s{};
    // static_param at offset 0x30
    const float* mForceExplodeFrame_s{};
    // aitree_variable at offset 0x38
    bool* mIsReflectThrownBullet_a{};

    // 0x40: the direction the beam moves in
    sead::Vector3f mMoveDir{sead::Vector3f::zero};
    // 0x4c: how fast the beam moves
    f32 mSpeed{};

private:
    // 0x50..0x70: the beam's physics bodies and its remaining runtime state, not modelled yet
    u8 _50[0x20]{};
};
KSYS_CHECK_SIZE_NX150(BeamMove, 0x70);

}  // namespace uking::action
