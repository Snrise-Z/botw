#pragma once

#include "Game/Actor/Action/actionCurveMoveToTargetBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GoronHeroDescendentJump : public CurveMoveToTargetBase {
    SEAD_RTTI_OVERRIDE(GoronHeroDescendentJump, CurveMoveToTargetBase)
public:
    explicit GoronHeroDescendentJump(const InitArg& arg);
    ~GoronHeroDescendentJump() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void onStartMove() override;
    void updateMovePos(sead::Vector3f& pos, f32 dist) override;
    void getTargetPos(sead::Vector3f* pos) const override;
    f32 getJumpHeight(const sead::Vector3f& from, const sead::Vector3f& to) const override;

    /// Returns whether the ground is within @a dist below the actor.
    bool isGroundWithinDistanceBelow(f32 dist) const;

    // dynamic_param at offset 0x68
    bool* mIsIntoCannon_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mJumpTargetPos_d{};
};

}  // namespace uking::action
