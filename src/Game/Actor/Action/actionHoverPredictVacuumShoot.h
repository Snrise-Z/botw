#pragma once

#include "Game/Actor/Action/actionPredictVacuumShoot.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class HoverPredictVacuumShoot : public PredictVacuumShoot {
    SEAD_RTTI_OVERRIDE(HoverPredictVacuumShoot, PredictVacuumShoot)
public:
    explicit HoverPredictVacuumShoot(const InitArg& arg);
    ~HoverPredictVacuumShoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void applyPosReduceRatio() override;

    // 0x130
    ksys::act::CCAccessor mCCAccessor;
};
KSYS_CHECK_SIZE_NX150(HoverPredictVacuumShoot, 0x138);

}  // namespace uking::action
