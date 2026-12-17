#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiCheckLineOfSightSelector.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseCheckLineOfSightSelector : public CheckLineOfSightSelector {
    SEAD_RTTI_OVERRIDE(HorseCheckLineOfSightSelector, CheckLineOfSightSelector)
public:
    explicit HorseCheckLineOfSightSelector(const InitArg& arg);
    ~HorseCheckLineOfSightSelector() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    void getPreferredDir(sead::Vector3f& out) const override;
};

}  // namespace uking::ai
