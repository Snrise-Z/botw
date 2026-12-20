#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AddNoiseToTargetPos : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AddNoiseToTargetPos, ksys::act::ai::Ai)
public:
    explicit AddNoiseToTargetPos(const InitArg& arg);
    ~AddNoiseToTargetPos() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Computes the position the child AI should target: @a target_pos moved by the noise offset
    /// @a noise_offset, kept in front of the actor.
    void calcTargetPosWithNoise(sead::Vector3f* out, const sead::Vector3f* target_pos,
                                const sead::Vector3f* noise_offset) const;

    // static_param at offset 0x38
    const float* mRandYMin_s{};
    // static_param at offset 0x40
    const float* mRandYMax_s{};
    // static_param at offset 0x48
    const float* mRandLeftMax_s{};
    // static_param at offset 0x50
    const float* mRandRightMax_s{};
    // static_param at offset 0x58
    const float* mRandDistMin_s{};
    // static_param at offset 0x60
    const float* mRandDistMax_s{};
    // static_param at offset 0x68
    const bool* mIsUpdateEveryFrame_s{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
    // 0x78: random offset that is added to the target position.
    sead::Vector3f mNoiseOffset{};
};
KSYS_CHECK_SIZE_NX150(AddNoiseToTargetPos, 0x88);

}  // namespace uking::ai
