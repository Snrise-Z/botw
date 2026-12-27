#include "Game/Actor/AI/behaviorForceConfront.h"

#include <mc/seadCoreInfo.h>
#include "Game/Actor/Damage/actDamageInfoMgr.h"

namespace uking::behavior {

ForceConfront::ForceConfront(const InitArg& arg) : Behavior(arg) {}

ForceConfront::~ForceConfront() = default;

bool ForceConfront::init_(sead::Heap* heap) {
    return true;
}

void ForceConfront::enter() {
    if (auto* mgr = uking::act::DamageInfoMgr::instance())
        mgr->updateForceConfrontCount(sead::CoreInfo::getCurrentCoreId(), true);
}

void ForceConfront::calc() {}

void ForceConfront::leave() {
    if (auto* mgr = uking::act::DamageInfoMgr::instance())
        mgr->updateForceConfrontCount(sead::CoreInfo::getCurrentCoreId(), false);
}

void ForceConfront::loadParams() {}

}  // namespace uking::behavior
