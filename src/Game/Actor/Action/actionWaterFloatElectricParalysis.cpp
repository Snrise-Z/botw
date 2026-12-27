#include "Game/Actor/Action/actionWaterFloatElectricParalysis.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actCombatActor.h"

namespace uking::action {

WaterFloatElectricParalysis::WaterFloatElectricParalysis(const InitArg& arg)
    : OneTimeWaterFloatStopASPlay(arg) {}

WaterFloatElectricParalysis::~WaterFloatElectricParalysis() = default;

void WaterFloatElectricParalysis::loadParams_() {
    OneTimeWaterFloatStopASPlay::loadParams_();
}

void WaterFloatElectricParalysis::calc_() {
    OneTimeWaterFloatStopASPlay::calc_();

    if (auto* combat_actor = sead::DynamicCast<uking::act::CombatActor>(mActor)) {
        if (!combat_actor->hasElementState(4))
            setFinished();
    }
}

}  // namespace uking::action
