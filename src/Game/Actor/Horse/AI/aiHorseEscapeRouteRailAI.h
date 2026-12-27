#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Map/mapRouteRailMover.h"

namespace uking::ai {

class HorseEscapeRouteRailAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseEscapeRouteRailAI, ksys::act::ai::Ai)
public:
    explicit HorseEscapeRouteRailAI(const InitArg& arg);
    ~HorseEscapeRouteRailAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void changeToMoveToTargetPos(bool reset);

    const int* mCount_s{};
    const float* mUpdatePosDistance_s{};
    sead::Vector3f* mTargetPos_d{};
    ksys::map::RouteRailMover mRailMover;
    s32 mNumTargetsReached = 0;
};
KSYS_CHECK_SIZE_NX150(HorseEscapeRouteRailAI, 0xc8);

}  // namespace uking::ai
