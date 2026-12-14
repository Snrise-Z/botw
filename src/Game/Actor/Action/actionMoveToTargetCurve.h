#pragma once

#include "Game/Actor/Action/actionCurveMoveToTargetBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class MoveToTargetCurve : public CurveMoveToTargetBase {
    SEAD_RTTI_OVERRIDE(MoveToTargetCurve, CurveMoveToTargetBase)
public:
    explicit MoveToTargetCurve(const InitArg& arg);
    ~MoveToTargetCurve() override;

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

    // map_unit_param at offset 0x68
    const sead::Vector3f* mTargetPosition_m{};
};
KSYS_CHECK_SIZE_NX150(MoveToTargetCurve, 0x70);

}  // namespace uking::action
