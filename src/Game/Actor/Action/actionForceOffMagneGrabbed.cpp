#include "Game/Actor/Action/actionForceOffMagneGrabbed.h"

#include "Game/MagneMgr.h"

namespace uking::action {

ForceOffMagneGrabbed::ForceOffMagneGrabbed(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForceOffMagneGrabbed::~ForceOffMagneGrabbed() = default;

bool ForceOffMagneGrabbed::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ForceOffMagneGrabbed::oneShot_() {
    if (auto* mgr = MagneMgr::instance())
        mgr->forceOffMagneGrabbed();
    return true;
}

void ForceOffMagneGrabbed::loadParams_() {}

}  // namespace uking::action
