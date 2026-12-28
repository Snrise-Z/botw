#include "Game/Actor/AI/aiPriestBoss.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"

namespace uking::ai {

PriestBoss::PriestBoss(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PriestBoss::~PriestBoss() = default;

uking::act::PriestBossMetaAIUnit* PriestBoss::getPriestBossMetaAIUnit() {
    return sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
        *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a));
}

bool PriestBoss::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PriestBoss::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void PriestBoss::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PriestBoss::calc_() {}

void PriestBoss::loadParams_() {
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

}  // namespace uking::ai
