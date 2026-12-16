#pragma once

#include "Game/Actor/AI/aiPreyRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DuckRoot : public PreyRoot {
    SEAD_RTTI_OVERRIDE(DuckRoot, PreyRoot)
public:
    explicit DuckRoot(const InitArg& arg);
    ~DuckRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool isInDeepWater() const override;
    bool shouldChangeToInWaterAction() override;
    bool shouldChangeToFall() override;
    void updateStateTransition() override;
    void changeToNormalAction() override;

    void changeToWaterfallContactChild();
};
KSYS_CHECK_SIZE_NX150(DuckRoot, 0x208);

}  // namespace uking::ai
