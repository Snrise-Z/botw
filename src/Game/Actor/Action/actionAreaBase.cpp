#include "Game/Actor/Action/actionAreaBase.h"

#include "Game/Actor/Area/actAreaActor.h"

namespace uking::action {

AreaBase::AreaBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void AreaBase::loadParams_() {
    getMapUnitParam(&mEnableCharacterOn_m, "EnableCharacterOn");
}

void AreaBase::calc_() {
    auto* area_actor = sead::DynamicCast<uking::act::AreaActor>(mActor);
    if (!area_actor)
        return;

    if (area_actor->isCharacterStandingOnEnabled() != *mEnableCharacterOn_m)
        area_actor->setCharacterStandingOnEnabled(*mEnableCharacterOn_m != 0);
}

}  // namespace uking::action
