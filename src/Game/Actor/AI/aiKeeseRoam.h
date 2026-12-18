#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KeeseRoam : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(KeeseRoam, ksys::act::ai::Ai)
public:
    explicit KeeseRoam(const InitArg& arg);
    ~KeeseRoam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Picks a random roam position around the central position and writes it to @a pos.
    bool pickRoamTargetPos(sead::Vector3f* pos);
    /// Tries to pick a roam target up to @a count times and moves to the "移動" child on success.
    bool changeToMoveChild(s32 count);

    // static_param at offset 0x38
    const float* mMinOffsetY_s{};
    // static_param at offset 0x40
    const float* mMaxOffsetY_s{};
    // static_param at offset 0x48
    const float* mRoamRadius_s{};
    // static_param at offset 0x50
    const float* mMinMoveDist_s{};
    // static_param at offset 0x58
    const float* mMaxMoveDist_s{};
    // static_param at offset 0x60
    const float* mNoWaitRatio_s{};
    // dynamic_param at offset 0x68
    sead::Vector3f* mCentralPos_d{};
    // Set when a move target could not be found; the AI waits before retrying.
    // 0x70
    bool mWaitingToRetry{};
    // 0x74
    s32 mRetryWaitTimer{8};
};

KSYS_CHECK_SIZE_NX150(KeeseRoam, 0x78);

}  // namespace uking::ai
