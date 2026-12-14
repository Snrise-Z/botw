#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Map/mapRail.h"

namespace uking::ai {

class RailMoveRemains : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RailMoveRemains, ksys::act::ai::Ai)
public:
    explicit RailMoveRemains(const InitArg& arg);
    ~RailMoveRemains() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    virtual ksys::map::Rail* getRail();
    virtual ksys::map::RailMover* getRailMover();

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mReactivateTime_s{};
    // static_param at offset 0x40
    const float* mFrontCheckMinDist_s{};
    // static_param at offset 0x48
    const float* mFrontDirUpdateInterval_s{};
    // static_param at offset 0x50
    const float* mSpeedScale_s{};
    // static_param at offset 0x58
    const float* mInitPosByRailRatio_s{};
    // 0x60
    ksys::map::RailMover* mRailMover{};
    // 0x68
    sead::Vector3f mRailPos{};
    // 0x74
    sead::Vector3f mRailDir{};
};
KSYS_CHECK_SIZE_NX150(RailMoveRemains, 0x80);

}  // namespace uking::ai
