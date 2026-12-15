#include "Game/Actor/AI/aiWaitForCloseOrWaterSide.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

WaitForCloseOrWaterSide::WaitForCloseOrWaterSide(const InitArg& arg) : WaitForTargetClose(arg) {}

WaitForCloseOrWaterSide::~WaitForCloseOrWaterSide() = default;

bool WaitForCloseOrWaterSide::init_(sead::Heap* heap) {
    if (!WaitForTargetClose::init_(heap))
        return false;

    mWaterDistanceStats = ksys::StatisticsMgr::instance()->getStatsPointer("water_distance");
    return true;
}

void WaitForCloseOrWaterSide::enter_(ksys::act::ai::InlineParamPack* params) {
    WaitForTargetClose::enter_(params);
}

void WaitForCloseOrWaterSide::leave_() {
    WaitForTargetClose::leave_();
}

void WaitForCloseOrWaterSide::calc_() {
    WaitForTargetClose::calc_();
}

bool WaitForCloseOrWaterSide::shouldFinishWait(f32 distance) {
    if (WaitForTargetClose::shouldFinishWait(distance))
        return true;

    auto* stats_mgr = ksys::StatisticsMgr::instance();
    if (!stats_mgr)
        return false;

    f32 value = sead::Mathf::infinity();
    if (!stats_mgr->query(&value, 1, mWaterDistanceStats, mTargetPos_d))
        return false;

    value *= 200.0f;
    return value <= *mDistFromWater_s;
}

void WaitForCloseOrWaterSide::loadParams_() {
    WaitForTargetClose::loadParams_();
    getStaticParam(&mDistFromWater_s, "DistFromWater");
}

}  // namespace uking::ai
