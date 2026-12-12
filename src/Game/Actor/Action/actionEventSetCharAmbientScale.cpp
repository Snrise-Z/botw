#include "Game/Actor/Action/actionEventSetCharAmbientScale.h"
#include "KingSystem/World/worldManager.h"

namespace uking::action {

EventSetCharAmbientScale::EventSetCharAmbientScale(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventSetCharAmbientScale::~EventSetCharAmbientScale() = default;

bool EventSetCharAmbientScale::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventSetCharAmbientScale::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void EventSetCharAmbientScale::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventSetCharAmbientScale::loadParams_() {
    getDynamicParam(&mRscale_d, "Rscale");
    getDynamicParam(&mGscale_d, "Gscale");
    getDynamicParam(&mBscale_d, "Bscale");
}

void EventSetCharAmbientScale::calc_() {
    auto* mgr = ksys::world::Manager::instance();
    if (!mgr) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }

    const sead::Color4f color(*mRscale_d, *mGscale_d, *mBscale_d, 1.0f);
    mgr->getEnvMgr()->setCharAmbientScale(color);
    setFinished();
}

}  // namespace uking::action
