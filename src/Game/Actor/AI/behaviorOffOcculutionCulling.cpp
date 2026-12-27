#include "Game/Actor/AI/behaviorOffOcculutionCulling.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actLodState.h"

namespace uking::behavior {

OffOcculutionCulling::OffOcculutionCulling(const InitArg& arg) : Behavior(arg) {}

OffOcculutionCulling::~OffOcculutionCulling() = default;

bool OffOcculutionCulling::init_(sead::Heap*) {
    return true;
}

void OffOcculutionCulling::enter() {
    if (auto* lod = mActor->getLodState())
        lod->setOcclusionCullingEnabled(false);
}

void OffOcculutionCulling::calc() {
    if (auto* lod = mActor->getLodState())
        lod->setOcclusionCullingEnabled(false);
}

void OffOcculutionCulling::leave() {
    if (auto* lod = mActor->getLodState())
        lod->setOcclusionCullingEnabled(true);
}

void OffOcculutionCulling::loadParams() {}

}  // namespace uking::behavior
