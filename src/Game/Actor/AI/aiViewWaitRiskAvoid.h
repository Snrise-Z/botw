#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/AI/aiViewWait.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ViewWaitRiskAvoid : public ViewWait {
    SEAD_RTTI_OVERRIDE(ViewWaitRiskAvoid, ViewWait)
public:
    explicit ViewWaitRiskAvoid(const InitArg& arg);
    ~ViewWaitRiskAvoid() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool handleStateTransition() override;
    /// Changes to the "後ずさり回避" (back-step avoid) child.
    virtual void changeToBackStepAvoid();
    /// Changes to the "横移動回避" (side move avoid) child, stepping to the side given by
    /// @a rot_dir (-1 or 1).
    virtual void changeToSideMoveAvoid(s8 rot_dir);
    /// Handles the danger the actor is currently in.
    /// @returns whether the avoidance child was changed.
    virtual bool checkRiskAvoid();
    /// Writes the position of the chemical element that threatens the actor to @a pos.
    /// @returns whether the actor is in danger from a chemical element.
    /// The body (0x71005e6ee0) has not been decompiled yet; only its signature is known.
    virtual bool getRiskSourcePos(sead::Vector3f* pos);

protected:
    void calc_() override;

    /// @returns whether @a pos is within the actor's front angle.
    bool isPosInFrontAngle(const sead::Vector3f& pos);
    /// Adds @a delta to @a angle if the risk source at @a mtx is to the left of the direction
    /// the actor is facing or subtracts it if the source is to the right. The closer the source
    /// is to the direction of the enemy target, the smaller the adjustment becomes.
    /// Sources that are farther from the enemy target than @a max_dist (+1) are ignored unless
    /// @a force is set.
    void adjustRiskAvoidAngle(f32& angle, const sead::Vector3f& dir, const sead::Matrix34f& mtx,
                              bool force, f32 delta, f32 max_dist);

    // static_param at offset 0x60
    const int* mAvoidFrame_s{};
    // static_param at offset 0x68
    const float* mFrontAngle_s{};
    // static_param at offset 0x70
    const float* mSpaceAngle_s{};
    // static_param at offset 0x78
    const float* mSpaceDist_s{};
    // 0x80
    ksys::Timer mAvoidTimer;
};
KSYS_CHECK_SIZE_NX150(ViewWaitRiskAvoid, 0x90);

}  // namespace uking::ai
