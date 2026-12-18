#include "Game/Actor/Action/actionEventSetEnableGrass.h"

#include "KingSystem/Terrain/teraGrass.h"
#include "KingSystem/Terrain/terrain.h"

namespace uking::action {

EventSetEnableGrass::EventSetEnableGrass(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventSetEnableGrass::~EventSetEnableGrass() = default;

bool EventSetEnableGrass::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool EventSetEnableGrass::oneShot_() {
    if (auto* terrain = ksys::tera::Terrain::instance()) {
        if (terrain->mFlags & 2)
            terrain->getGrass()->setEnabled(*mEnable_d);
    }
    return true;
}

void EventSetEnableGrass::loadParams_() {
    getDynamicParam(&mEnable_d, "Enable");
}

}  // namespace uking::action
