#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AnimalRndMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AnimalRndMove, ksys::act::ai::Ai)
public:
    explicit AnimalRndMove(const InitArg& arg);
    ~AnimalRndMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Requests a move in the given direction. The direction may be null, in which case the
    /// implementation chooses one itself.
    virtual bool requestMoveInDir(const sead::Vector3f* dir);
    virtual bool hasPathToGoal();
    bool isGoalOutsideHomeRadiusOrNearSelf() const;
    bool isInNoEntryArea(const sead::Vector3f& pos) const;

    // static_param at offset 0x38
    const float* mSearchNextPathRadius_s{};
    // static_param at offset 0x40
    const float* mRadiusLimit_s{};
    // static_param at offset 0x48
    const float* mForwardDirDistCoefficient_s{};
    // static_param at offset 0x50
    const float* mDirRandomMinRatio_s{};
    // static_param at offset 0x58
    const float* mDirRangeAngle_s{};
    // static_param at offset 0x60
    const float* mRejectDistRatio_s{};
    // static_param at offset 0x68
    const float* mContinueAddSearchAngle_s{};
    // static_param at offset 0x70
    const float* mContinueReduceDistRatio_s{};
    // static_param at offset 0x78
    const float* mContinueReduceRejectDistRatio_s{};
    // map_unit_param at offset 0x80
    const float* mTerritoryArea_m{};
    // map_unit_param at offset 0x88
    const bool* mEnableNoEntryAreaCheck_m{};
    // aitree_variable at offset 0x90
    float* mFramesStuckOnTerrain_a{};
    // aitree_variable at offset 0x98
    bool* mIsStuckOnTerrain_a{};

    // 0xa0
    s32 mSearchRetryCount{};
    // 0xa4
    bool mUseTerritory{true};
};

KSYS_CHECK_SIZE_NX150(AnimalRndMove, 0xa8);

}  // namespace uking::ai
