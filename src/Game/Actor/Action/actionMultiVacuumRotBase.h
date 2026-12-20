#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionMultiVacuumBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class MultiVacuumRotBase : public MultiVacuumBase {
    SEAD_RTTI_OVERRIDE(MultiVacuumRotBase, MultiVacuumBase)
public:
    explicit MultiVacuumRotBase(const InitArg& arg);
    ~MultiVacuumRotBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x1c0
    const float* mRotSpd_s{};
    // static_param at offset 0x1c8
    const float* mPosReduceRatio_s{};
    // dynamic_param at offset 0x1d0
    sead::Vector3f* mTargetPos_d{};
    // 0x1d8: the actor's rotation matrix, refreshed by getActorRotationMatrix()
    sead::Matrix33f mRotationMtx;
    // 0x1fc: the current rotation angle, chased towards *mRotSpd_s
    f32 mRotation = 0.0f;
};
KSYS_CHECK_SIZE_NX150(MultiVacuumRotBase, 0x200);

}  // namespace uking::action
