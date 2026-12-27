#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::ai {

class RideHorseNonPlayer : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RideHorseNonPlayer, ksys::act::ai::Ai)
public:
    explicit RideHorseNonPlayer(const InitArg& arg);
    ~RideHorseNonPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void clearHorseBind();
    virtual bool shouldClearModelBindInfo();
    virtual void changeToRide();

    ksys::act::ModelBindInfo mModelBindInfo;
    s32 mFramesSinceEnter{};
};
KSYS_CHECK_SIZE_NX150(RideHorseNonPlayer, 0xe0);

}  // namespace uking::ai
