#include "Game/Actor/Action/actionGuardianChargeBeam.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/AOC/aocHardModeManager.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

GuardianChargeBeam::GuardianChargeBeam(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GuardianChargeBeam::~GuardianChargeBeam() = default;

bool GuardianChargeBeam::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GuardianChargeBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);

    mElapsedTime = 0.0;
    mTimeEnd = *mTime_s;

    auto* hard_mode_mgr = aoc::HardModeManager::instance();
    if (hard_mode_mgr && hard_mode_mgr->checkFlag(aoc::HardModeManager::Flag::EnableHardMode) &&
        hard_mode_mgr->isHardModeChangeOn(
            aoc::HardModeManager::HardModeChange::RandomizeGuardianChargeBeam) &&
        sead::GlobalRandom::instance()->getU32(5) == 0) {
        mTimeEnd += *mTimeRand_s;
    }
}

void GuardianChargeBeam::leave_() {
    ksys::act::ai::Action::leave_();
}

void GuardianChargeBeam::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mChargeRadius_s, "ChargeRadius");
    getStaticParam(&mColor_s, "Color");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the compiler tests the boolean result of chase() with a non-zero test instead of
// a single-bit test; the branch taken is the same.
void GuardianChargeBeam::calc_() {
    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    if (sead::Mathf::chase(&mElapsedTime, mTimeEnd, delta))
        setFinished();
}

}  // namespace uking::action
