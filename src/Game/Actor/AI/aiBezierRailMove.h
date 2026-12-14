#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Map/mapRailMover.h"

namespace uking::ai {

class BezierRailMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BezierRailMove, ksys::act::ai::Ai)
public:
    explicit BezierRailMove(const InitArg& arg);
    ~BezierRailMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void changeToNextRailMove();

protected:
    virtual void onReachRailPoint();

    // static_param at offset 0x38
    const bool* mIsIgnoreNoWaitStopPoint_s{};
    // 0x40
    ksys::map::RailMover mRailMover{};
};
KSYS_CHECK_SIZE_NX150(BezierRailMove, 0xa0);

}  // namespace uking::ai
