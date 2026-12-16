#include "Game/Actor/Action/actionEventSetFogDirect.h"

#include "KingSystem/World/worldManager.h"

namespace uking::action {

EventSetFogDirect::EventSetFogDirect(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventSetFogDirect::~EventSetFogDirect() = default;

bool EventSetFogDirect::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventSetFogDirect::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void EventSetFogDirect::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventSetFogDirect::loadParams_() {
    getDynamicParam(&mFogRatio_d, "FogRatio");
    getDynamicParam(&mNear_d, "Near");
    getDynamicParam(&mFar_d, "Far");
    getDynamicParam(&mNearUse_d, "NearUse");
    getDynamicParam(&mInstantSW_d, "InstantSW");
    getDynamicParam(&mFarUse_d, "FarUse");
}

// NON_MATCHING: only the order in which the parameters are loaded from memory differs (the far
// fog distance is loaded before the fog ratio and the near fog distance). The values passed to
// setFogDirect are identical.
void EventSetFogDirect::calc_() {
    if (isFailed())
        return;

    auto* env = ksys::world::Manager::instance()->getEnvMgr();
    env->setFogDirect(*mNearUse_d, *mInstantSW_d, *mFarUse_d, *mFogRatio_d, *mNear_d, *mFar_d);
    setFinished();
}

}  // namespace uking::action
