#include "Game/Actor/Action/actionControllerRumble.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/System/Rumble.h"

namespace uking::action {

ControllerRumble::ControllerRumble(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void ControllerRumble::enter_(ksys::act::ai::InlineParamPack* params) {
    setFinished();

    mPattern = *mPattern_s;
    mCount = sead::Mathi::max(*mCount_d, 1);

    if (auto* rumble = ksys::Rumble::instance())
        rumble->start(mPattern, mCount);
}

void ControllerRumble::loadParams_() {
    getStaticParam(&mPattern_s, "Pattern");
    getDynamicParam_2(&mCount_d, "Count");
}

}  // namespace uking::action
