#include "Game/Actor/Action/actionForestGiantWakeUp.h"

#include "Game/Actor/actDynamicActor.h"

namespace uking::action {

ForestGiantWakeUp::ForestGiantWakeUp(const InitArg& arg) : PlayASForAnimalUnit(arg) {}

ForestGiantWakeUp::~ForestGiantWakeUp() = default;

bool ForestGiantWakeUp::init_(sead::Heap* heap) {
    return PlayASForAnimalUnit::init_(heap);
}

void ForestGiantWakeUp::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayASForAnimalUnit::enter_(params);
    if (auto* actor = sead::DynamicCast<act::DynamicActor>(mActor))
        actor->setSmallRagdollReactionEnabled(false);
}

void ForestGiantWakeUp::leave_() {
    if (auto* actor = sead::DynamicCast<act::DynamicActor>(mActor))
        actor->setSmallRagdollReactionEnabled(true);
    PlayASForAnimalUnit::leave_();
}

void ForestGiantWakeUp::loadParams_() {
    PlayASForAnimalUnit::loadParams_();
}

void ForestGiantWakeUp::calc_() {
    PlayASForAnimalUnit::calc_();
}

}  // namespace uking::action
