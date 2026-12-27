#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class MoveToCameraFrontXZ : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(MoveToCameraFrontXZ, ksys::act::ai::Ai)
public:
    explicit MoveToCameraFrontXZ(const InitArg& arg);
    ~MoveToCameraFrontXZ() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mReverseTimer_s{};
    // static_param at offset 0x40
    const int* mReverseCount_s{};
    // static_param at offset 0x48
    const int* mWeaponIdx_s{};
    // static_param at offset 0x50
    const float* mDistFromPlayer_s{};
    // static_param at offset 0x58
    const float* mMinDistFromPlayer_s{};
    // static_param at offset 0x60
    const float* mAvoidPlayerDist_s{};
    // static_param at offset 0x68
    const float* mAddLineCheckNavRadius_s{};
    // static_param at offset 0x70
    const float* mReachableRadius_s{};
    // static_param at offset 0x78
    const bool* mIsSuccessByLineReachable_s{};
    f32 mReverseTimer = 0.0f;
    s32 mReverseCount = 0;
    sead::Vector3f mTargetPos{0.0f, 0.0f, 0.0f};

    void calc_() override;

private:
    bool calcFrontTargetPos(sead::Vector3f* out) const;
    void changeToPlayerAvoidMove(const sead::Vector3f& pos, const sead::Vector3f& target);
    bool isModelOffsetPosVisible() const;
    void calcPlayerAvoidPos(sead::Vector3f* out, const sead::Vector3f& pos,
                            const sead::Vector3f& target) const;
};
KSYS_CHECK_SIZE_NX150(MoveToCameraFrontXZ, 0x98);

}  // namespace uking::ai
